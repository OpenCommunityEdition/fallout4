#include "f4_common.h"
#include <string.h>

// @f4 0x142641ba0
// sha224_init
namespace f4m_142641bb0 {
struct sha256_state {
    unsigned long long length;
    unsigned int state[8];
    unsigned int curlen;
};

extern void crypt_argchk(const char*, const char*, int);

void __fastcall fn_142641bb0(sha256_state* md) {
    if (!md) {
        crypt_argchk("md != NULL", "src\\hashes\\sha2\\sha224.c", 0x2e);
    }
    md->curlen = 0;
    md->length = 0;
    md->state[0] = 0xc1059ed8u;
    md->state[1] = 0x367cd507u;
    md->state[2] = 0x3070dd17u;
    md->state[3] = 0xf70e5939u;
    md->state[4] = 0xffc00b31u;
    md->state[5] = 0x68581511u;
    md->state[6] = 0x64f98fa7u;
    md->state[7] = 0xbefa4fa4u;
}
}   // namespace f4m_142641bb0

// @f4 0x142641c10
// sha224_done
namespace f4m_142641c20 {
struct hash_state;

extern "C" void crypt_argchk(const char *expr, const char *file, int line);
extern "C" int sha256_done(hash_state *, unsigned char *);

int sha224_done_f(hash_state *md, unsigned char *out) {
    unsigned char tmp[28];
    if (md == 0)
        crypt_argchk("md != NULL", "src\\hashes\\sha2\\sha224.c", 0x48);
    if (out == 0)
        crypt_argchk("out != NULL", "src\\hashes\\sha2\\sha224.c", 0x49);
    int result = sha256_done(md, tmp);
    *(unsigned __int64 *)(out) = *(unsigned __int64 *)(tmp);
    *(unsigned __int64 *)(out + 8) = *(unsigned __int64 *)(tmp + 8);
    *(unsigned __int64 *)(out + 0x10) = *(unsigned __int64 *)(tmp + 0x10);
    *(unsigned int *)(out + 0x18) = *(unsigned int *)(tmp + 0x18);
    return result;
}
}   // namespace f4m_142641c20

// @f4 0x142641cb0
// sha224_test
namespace f4m_142641cc0 {
struct hash_state {
    uint64_t count;
    uint32_t state[8];
    uint32_t unk28;
    uint8_t unk2c[0xe4];
};

struct HashCheckEntry_142641cc0 {
    const char* text;
    uint8_t expected[0x1c];
    uint32_t unk24;
};

extern HashCheckEntry_142641cc0 DAT_1430577a0[];

void sha256_process(hash_state* state, const char* data, size_t length);
int sha256_done(hash_state* state, uint8_t* digest);

int sha224_test_f()
{
    HashCheckEntry_142641cc0* entries = DAT_1430577a0;
    HashCheckEntry_142641cc0* entry = entries;
    int index = 0;
    for (; index < 2; ++index, ++entry) {
        const char* text = entry->text;
        uint8_t digest[0x20];
        uint8_t computed[0x1c];
        hash_state state;
        state.unk28 = 0;
        state.count = 0;
        state.state[0] = 0xc1059ed8;
        state.state[1] = 0x367cd507;
        state.state[2] = 0x3070dd17;
        state.state[3] = 0xf70e5939;
        state.state[4] = 0xffc00b31;
        state.state[5] = 0x68581511;
        state.state[6] = 0x64f98fa7;
        state.state[7] = 0xbefa4fa4;
        sha256_process(&state, text, strlen(text));
        sha256_done(&state, digest);
        memcpy(computed, digest, 0x1c);
        if (memcmp(computed, entries[index].expected, 0x1c) != 0)
            return 5;
    }
    return 0;
}
}   // namespace f4m_142641cc0
