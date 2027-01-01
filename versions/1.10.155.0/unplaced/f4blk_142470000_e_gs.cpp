#include "f4_common.h"


// 1.10.163: 0x14247ef60
namespace f4m_14247ef60 {
// The deflate stream the game passes to zlib's deflateInit2_/deflateEnd.  The
// stream size the game records is 0x58 (z_stream on Win64).
struct ZStream {
    void* nextIn;
    uint32_t availIn;
    uint32_t totalIn;
    void* nextOut;
    uint32_t availOut;
    uint32_t totalOut;
    char* msg;
    void* state;
    void* (*zalloc)(void*, uint32_t, uint32_t);
    void (*zfree)(void*, void*);
    void* opaque;
    int32_t dataType;
    uint32_t adler;
    uint32_t reserved;
};

// The compressor object: a deflate stream followed by its configuration.
struct DeflateCompressor {
    char before[0x160];
    ZStream stream;
    char gap[0xc];
    uint32_t state;
    int32_t idatLevel;
    int32_t idatMethod;
    int32_t idatWindowBits;
    int32_t idatMemLevel;
    int32_t idatStrategy;
    int32_t textLevel;
    int32_t textMethod;
    int32_t textWindowBits;
    int32_t textMemLevel;
    int32_t textStrategy;
};

int FUN_141b657d0(ZStream* stream);
int FUN_141b658b0(ZStream* stream, int level, int method, int windowBits, int memLevel, int strategy, const char* version, int streamSize);
char* FUN_14245f420(char* buffer, size_t capacity, char* end, const char* text);
void __declspec(noreturn) FUN_14245fc40(DeflateCompressor* compressor, const char* message);
extern const char DAT_142d8f0bc[];
namespace alt {
void FUN_14245fc40(DeflateCompressor*, const char*);
}

void FUN_14247ef60(DeflateCompressor* compressor, int mode) {
    const uint32_t state = compressor->state;
    if (state & 4)
        FUN_14245fc40(compressor, "zstream already in use (internal error)");

    int result = 0;
    const char* context;
    if (state != static_cast<uint32_t>(mode)) {
        if (state != 0) {
            result = FUN_141b657d0(&compressor->stream);
            context = DAT_142d8f0bc;
            compressor->state = 0;
        }
        if (result == 0) {
            switch ((unsigned)mode) {
            case 1:
                result = FUN_141b658b0(&compressor->stream, compressor->idatLevel, compressor->idatMethod, compressor->idatWindowBits,
                                       compressor->idatMemLevel, compressor->idatStrategy, "1.2.7", 0x58);
                context = "IDAT";
                break;
            case 2:
                result = FUN_141b658b0(&compressor->stream, compressor->textLevel, compressor->textMethod, compressor->textWindowBits,
                                       compressor->textMemLevel, compressor->textStrategy, "1.2.7", 0x58);
                context = "text";
                break;
            default:
                alt::FUN_14245fc40(compressor, "invalid zlib state");
                __assume(0);
            }
        }
        if (result == 0) {
            compressor->state = mode;
        } else {
        char message[0x40];
        char* end = FUN_14245f420(message, sizeof(message), 0, "zlib failed to initialize compressor (");
        end = FUN_14245f420(message, sizeof(message), end, context);
        switch (result) {
        case -6:
            end = FUN_14245f420(message, sizeof(message), end, ") version error");
            break;
        case -4:
            end = FUN_14245f420(message, sizeof(message), end, ") memory error");
            break;
        case -2:
            end = FUN_14245f420(message, sizeof(message), end, ") stream error");
            break;
        default:
            end = FUN_14245f420(message, sizeof(message), end, ") unknown error");
            break;
        }
        alt::FUN_14245fc40(compressor, message);
        __assume(0);
        }
    }
    compressor->state |= 4;
}
}   // namespace f4m_14247ef60
