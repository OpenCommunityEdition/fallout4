#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <setjmp.h>

// @f4 0x142479a10
// png_crc_read
namespace f4m_142479a20 {
void png_calculate_crc(void*, void*, void*);
void png_read_data_f(void*);

void png_crc_read_f(void* object, void* object2, void* object3)
{
    if (object != 0) {
        png_read_data_f(object);
        png_calculate_crc(object, object2, object3);
    }
}
}   // namespace f4m_142479a20

// @f4 0x142479a60
// png_crc_error
namespace f4m_142479a70 {
// png_crc_error  // src: PDB 1.10.155
// Consumes the four CRC bytes that follow a PNG chunk and reports whether they
// disagree with the running CRC. When the caller's CRC handling already covers
// the check for this chunk, the bytes are still read but never compared.

struct png_state  // layout is private to the PNG reader
{
    char pad_000[0x158];
    unsigned int flags;      // 0x158: CRC handling action bits  // src: reasoned
    char pad_15c[0x210 - 0x15c];
    unsigned int mode;       // 0x210: reader mode bits  // src: reasoned
    char pad_214[0x254 - 0x214];
    unsigned int crc;        // 0x254: running CRC of the current chunk  // src: reasoned
    char pad_258[0x4b0 - 0x258];
    unsigned int chunk_state;  // 0x4b0  // src: reasoned
};

void png_read_data_f(void* png_ptr, unsigned char* data, unsigned int length);  // png_read_data  // src: PDB 1.10.155

int png_crc_error_f(void* png)
{
    png_state* png_ptr = (png_state*)png;
    unsigned char crc_bytes[4];
    int compare = 1;  // default: crc error

    if ((png_ptr->mode & 0x20000000) != 0)
    {
        if ((png_ptr->flags & 0x300) == 0x300)
            compare = 0;
    }
    else
    {
        if ((png_ptr->flags & 0x800) != 0)
            compare = 0;
    }

    png_ptr->chunk_state = 0x81;
    png_read_data_f(png_ptr, crc_bytes, 4);

    if (compare != 0)
    {
        unsigned int crc = crc_bytes[0];
        crc = (crc << 8) + crc_bytes[1];
        crc = (crc << 8) + crc_bytes[2];
        crc = (crc << 8) + crc_bytes[3];
        return (crc != png_ptr->crc);
    }

    return 0;
}
}   // namespace f4m_142479a70

// @f4 0x14247ab90
// png_read_filter_row
namespace f4m_14247aba0 {
extern uint8_t DAT_14247a890;
extern uint8_t DAT_14247a8e0;
extern uint8_t DAT_14247a920;
void FUN_14247aa50();
void FUN_14247a990();

struct Handler_14247aba0 {
    uint8_t unk000[0x272];
    uint8_t mode;
    uint8_t unk273[0x4c0 - 0x273];
    void* handler1;
    void* handler2;
    void* handler3;
    void* handler4;
};

void png_read_filter_row_f(Handler_14247aba0* self, void* arg2, void* arg3, void* arg4, int index)
{
    if (self->handler1 == 0)
    {
        uint32_t aligned = (self->mode + 7) & 0xfffffff8;
        self->handler1 = &DAT_14247a890;
        self->handler2 = &DAT_14247a8e0;
        self->handler3 = &DAT_14247a920;
        self->handler4 = (aligned == 8) ? (void*)&FUN_14247a990 : (void*)&FUN_14247aa50;
    }

    int slot = index;
    uint32_t check = (uint32_t)(slot - 1);
    if (check <= 3)
    {
        void** handlers = &self->handler1;
        typedef void (*HandlerFn_14247aba0)(void*, void*, void*);
        ((HandlerFn_14247aba0)handlers[slot - 1])(arg2, arg3, arg4);
    }
}
}   // namespace f4m_14247aba0

// @f4 0x14247b560
// png_handle_IEND
namespace f4m_14247b570 {
// png_handle_IEND: validate and process the IEND chunk // src: PDB 1.10.155

typedef struct png_struct png_struct;

__declspec(noreturn) void png_error_f(png_struct *png_ptr, const char *message);  // png_error
extern void png_warning_f(png_struct *png_ptr, const char *message);  // png_warning
extern int png_crc_finish(png_struct *png_ptr, unsigned int length);
extern const char DAT_14302bac0[];  // "No image in file"
extern const char DAT_14302bad8[];  // "Incorrect IEND chunk length"

int png_handle_IEND_f(png_struct *png_ptr, __int64 a2, unsigned int length)
{
    int flag_field = *(__int32 *)((__int64)png_ptr + 0x154);
    if ((flag_field & 1) && (flag_field & 4)) {
        *(__int32 *)((__int64)png_ptr + 0x154) = flag_field | 0x18;
        if (length != 0) {
            png_warning_f(png_ptr, DAT_14302bad8);
        }
        return png_crc_finish(png_ptr, length);
    }
    png_error_f(png_ptr, DAT_14302bac0);
}
}   // namespace f4m_14247b570

// @f4 0x14247b780
// png_handle_sBIT
namespace f4m_14247b790 {
// src: PNG specification significant-bits channel names
struct PngSignificantBits
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t gray;
    uint8_t alpha;
};

// src: reasoned from the decoder state used by the chunk handler
struct PngReadState
{
    jmp_buf jumpBuffer;
    void (*longJump)(jmp_buf, int);
    void (*error)(PngReadState*, const char*);
    void (*warning)(PngReadState*, const char*);
    void* errorContext;
    void (*writeData)(PngReadState*, uint8_t*, size_t);
    void (*readData)(PngReadState*, uint8_t*, size_t);
    void* ioContext;
    void (*readTransform)(PngReadState*, void*, uint8_t*);
    void (*writeTransform)(PngReadState*, void*, uint8_t*);
    void* transformContext;
    uint8_t transformDepth;
    uint8_t transformChannels;
    uint32_t mode;

    uint32_t flags;
    uint32_t transformations;
    struct
    {
        const uint8_t* nextInput;
        uint32_t availableInput;
        uint32_t totalInput;
        uint8_t* nextOutput;
        uint32_t availableOutput;
        uint32_t totalOutput;
        const char* message;
        void* state;
        void* (*allocate)(void*, unsigned int, unsigned int);
        void (*free)(void*, void*);
        void* allocatorContext;
        int dataType;
        uint32_t checksum;
        uint32_t reserved;
    } zstream;
    uint8_t* compressionBuffer;
    size_t compressionBufferSize;
    int compressionLevel;
    int compressionMethod;
    int compressionWindowBits;
    int compressionMemoryLevel;
    int compressionStrategy;
    int activeCompressionLevel;
    int activeCompressionMethod;
    int activeCompressionWindowBits;
    int activeCompressionMemoryLevel;
    int activeCompressionStrategy;
    int textCompressionLevel;
    int textCompressionMethod;
    int textCompressionWindowBits;
    int textCompressionMemoryLevel;
    int textCompressionStrategy;
    uint32_t width;
    uint32_t height;
    uint32_t rowCount;
    uint32_t userWidth;
    size_t rowBytes;
    uint32_t interlacedWidth;
    uint32_t rowNumber;
    uint8_t* previousRow;
    uint8_t* row;
    uint8_t* subFilterRow;
    uint8_t* upFilterRow;
    uint8_t* averageFilterRow;
    uint8_t* paethFilterRow;
    uint32_t idatSize;
    uint32_t crc;
    uint8_t* palette;
    uint16_t paletteSize;
    uint16_t transparencyCount;
    uint8_t compressionType;
    uint8_t filterType;
    uint8_t interlaceType;
    uint8_t colorType;
    uint8_t bitDepth;
    uint8_t userBitDepth;
    uint8_t pixelDepth;
    uint8_t channels;

    // Other decoder state precedes the significant-bits record.
    uint32_t : 32;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    PngSignificantBits significantBits;
};

// src: reasoned from the image metadata validity check
struct PngImageInfo
{
    uint32_t width;
    uint32_t height;
    uint32_t valid;
};

static_assert(offsetof(PngReadState, mode) == 0x154, "PNG decoder mode");
static_assert(offsetof(PngReadState, colorType) == 0x26F, "PNG decoder color type");
static_assert(offsetof(PngReadState, channels) == 0x273, "PNG decoder channel count");
static_assert(offsetof(PngReadState, significantBits) == 0x2F0, "PNG decoder significant bits");

void png_warning_f(PngReadState* png, const char* message);
void png_error_f(PngReadState* png, const char* message);
void png_read_data_f(PngReadState* png, uint8_t* data, size_t length);
void png_calculate_crc(PngReadState* png, const uint8_t* data, size_t length);
int png_crc_finish(PngReadState* png, uint32_t skip);
void png_set_sBIT(void* png, void* info, const void* significantBits);

// src: reasoned from the sBIT chunk diagnostics and decoder behavior
void png_handle_sBIT(PngReadState* png, PngImageInfo* info, uint32_t length)
{
    // src: reasoned from the chunk ordering and metadata checks
    const uint32_t haveIHDR = 1;
    const uint32_t havePLTE = 2;
    const uint32_t haveIDAT = 4;
    const uint32_t validSBIT = 2;
    // src: PNG specification color types
    const uint8_t paletteColor = 3;
    const uint8_t colorMask = 2;
    const uint32_t mode = png->mode;
    uint8_t samples[4] = {0, 0, 0, 0};

    if (!(mode & haveIHDR))
    {
        png_error_f(png, "Missing IHDR before sBIT");
        __assume(0);
    }
    if (mode & haveIDAT)
    {
        png_warning_f(png, "Invalid sBIT after IDAT");
        png_crc_finish(png, length);
        return;
    }
    if (mode & havePLTE)
        png_warning_f(png, "Out of place sBIT chunk");

    if (info != NULL && (info->valid & validSBIT))
    {
        png_warning_f(png, "Duplicate sBIT chunk");
        png_crc_finish(png, length);
        return;
    }

    size_t sampleCount;
    if (png->colorType == paletteColor)
        sampleCount = 3;
    else
        sampleCount = png->channels;
    if (length != sampleCount || length > sizeof(samples))
    {
        png_warning_f(png, "Incorrect sBIT chunk length");
        png_crc_finish(png, length);
    }
    else
    {
        png_read_data_f(png, samples, sampleCount);
        png_calculate_crc(png, samples, sampleCount);
        if (png_crc_finish(png, 0))
            return;

        png->significantBits.red = samples[0];
        if (png->colorType & colorMask)
        {
            png->significantBits.green = samples[1];
            png->significantBits.blue = samples[2];
            png->significantBits.alpha = samples[3];
        }
        else
        {
            png->significantBits.gray = samples[0];
            png->significantBits.green = samples[0];
            png->significantBits.blue = samples[0];
            png->significantBits.alpha = samples[1];
        }
        png_set_sBIT(png, info, &png->significantBits);
    }
}
}   // namespace f4m_14247b790
