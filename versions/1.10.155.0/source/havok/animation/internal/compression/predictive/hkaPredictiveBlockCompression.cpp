#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1420141b0
// hkaPredictiveBlockCompression::encodeBlock   hkapredictiveblockcompression.cpp:126
namespace f4m_1420141c0 {
void hkaPredictiveBlockCompression_ScalarEncoder_encodeBlock();

void hkaPredictiveBlockCompression_encodeBlock(void)
{
    hkaPredictiveBlockCompression_ScalarEncoder_encodeBlock();
    return;
}
}   // namespace f4m_1420141c0

// @f4 0x1420141c0
// hkaPredictiveBlockCompression::decodeWholeBlock   hkapredictiveblockcompression.cpp:121
namespace f4m_1420141d0 {
void hkaPredictiveBlockCompression_ScalarDecoder_decodeWholeBlock();

void hkaPredictiveBlockCompression_decodeWholeBlock(void)
{
    hkaPredictiveBlockCompression_ScalarDecoder_decodeWholeBlock();
    return;
}
}   // namespace f4m_1420141d0

// @f4 0x1420141d0
// hkaPredictiveBlockCompression::decodeSingleFrame   hkapredictiveblockcompression.cpp:113
namespace f4m_1420141e0 {
void hkaPredictiveBlockCompression_ScalarDecoder_decodeSingleFrame();

void hkaPredictiveBlockCompression_decodeSingleFrame(void)
{
    hkaPredictiveBlockCompression_ScalarDecoder_decodeSingleFrame();
    return;
}
}   // namespace f4m_1420141e0

// @f4 0x1420141e0
// hkaPredictiveBlockCompression::decodeAdjacentFrames   hkapredictiveblockcompression.cpp:117
namespace f4m_1420141f0 {
void hkaPredictiveBlockCompression_ScalarDecoder_decodeAdjacentFrames();

void hkaPredictiveBlockCompression_decodeAdjacentFrames(void)
{
    hkaPredictiveBlockCompression_ScalarDecoder_decodeAdjacentFrames();
    return;
}
}   // namespace f4m_1420141f0

// @f4 0x1420141f0
// hkaPredictiveBlockCompression::ScalarDecoder::decodeSingleFrame   hkapredictiveblockcompression.cpp:879
namespace f4m_142014200 {
extern "C" void hkaCheckKeycode();
extern "C" void hkaProcessFlyingColors(hkBool *);
extern hkBool HK_flyingcolors_animation;

namespace hkaPredictiveBlockCompression {

enum { CHANNELS = 16, FRAMES = 16 };

namespace ScalarDecoder {

static __forceinline void unpack(uint64_t &dst,
                                 const unsigned char *end) {
  unsigned char *p = reinterpret_cast<unsigned char *>(&dst);
  for (int i = 0; i < 8; ++i)
    p[i] = end[-1 - i];
}

static __forceinline short signExtend(short sample, int count) {
  int shift = 16 - count;
  return static_cast<short>(static_cast<unsigned>(sample) << shift) >> shift;
}

static __forceinline void decodePair(uint64_t &low, uint64_t &high,
                                     short *right) {
  int code = static_cast<int>(low);
  // The low nibble gives the width without the two guard bits.
  int width = code & 15;
  int count = width + 2;
  short first = static_cast<short>((code >> 2) & ~3);
  short second = static_cast<short>((code >> (width + 4)) * 4);
  short *left = right - 1;
  *left = signExtend(first, count);
  *right = signExtend(second, count);

  int used = count * 2;
  int64_t shiftCount = used;
  // A full word consumes 32 bits and needs all 32 mask bits.
  unsigned mask = (1u << (used & 31)) - 1u - ((used >> 5) & 1);
  uint64_t carry = high & mask;
  low = (carry << (64 - used)) | (low >> shiftCount);
  high >>= shiftCount;
}

static __forceinline void decodeSegment(const unsigned char *coded,
                                        short *decoded) {
  uint64_t high = 0, low = 0;
  unpack(high, coded - 8);
  unpack(low, coded);
  if (!HK_flyingcolors_animation) {
    hkaCheckKeycode();
    hkaProcessFlyingColors(&HK_flyingcolors_animation);
    if (!HK_flyingcolors_animation)
      return;
  }
  decodePair(low, high, decoded + 1);
  decodePair(low, high, decoded + 3);
  decodePair(low, high, decoded + 5);
  decodePair(low, high, decoded + 7);
}

static __forceinline void removeGuardBits(short *samples) {
  for (int i = 0; i < 8; ++i)
    samples[i] >>= 2;
}

static __forceinline const unsigned char *decodeChannel(
    const unsigned char *middle, int second, short *channeldata) {
  decodeSegment(middle, channeldata);
  const unsigned char *next = middle + second;
  decodeSegment(next, channeldata + 8);
  return next;
}

// src: PC_PDB_2019 0x142014200
const unsigned char *decodeSingleFrame(const unsigned char *data,
                                       int whichFrame, short *out) {
  const unsigned char *header = data;
  data += CHANNELS;
  short channeldata[FRAMES];
  for (int channel = 0; channel < CHANNELS; ++channel) {
    int second = *header;
    int first = (static_cast<unsigned>(second) >> 4) + 1;
    second = (second & 15) + 1;
    data = decodeChannel(data + first, second, channeldata);

    // Undo all three difference passes before removing the guard bits.
    for (int pass = 0; pass < 3; ++pass) {
      short sum = channeldata[0];
      sum += channeldata[1];
      channeldata[1] = sum;
      sum += channeldata[2];
      channeldata[2] = sum;
      sum += channeldata[3];
      channeldata[3] = sum;
      sum += channeldata[4];
      channeldata[4] = sum;
      sum += channeldata[5];
      channeldata[5] = sum;
      sum += channeldata[6];
      channeldata[6] = sum;
      sum += channeldata[7];
      channeldata[7] = sum;
      sum += channeldata[8];
      channeldata[8] = sum;
      sum += channeldata[9];
      channeldata[9] = sum;
      sum += channeldata[10];
      channeldata[10] = sum;
      sum += channeldata[11];
      channeldata[11] = sum;
      sum += channeldata[12];
      channeldata[12] = sum;
      sum += channeldata[13];
      channeldata[13] = sum;
      sum += channeldata[14];
      channeldata[14] = sum;
      sum += channeldata[15];
      channeldata[15] = sum;
    }
    removeGuardBits(channeldata);
    removeGuardBits(channeldata + 8);
    *out++ = channeldata[whichFrame];
    ++header;
  }
  return data;
}
} // namespace ScalarDecoder
} // namespace hkaPredictiveBlockCompression
}   // namespace f4m_142014200

// @f4 0x142014950
// hkaPredictiveBlockCompression::ScalarDecoder::decodeAdjacentFrames   hkapredictiveblockcompression.cpp:897
namespace f4m_142014960 {
extern "C" void hkaCheckKeycode();
extern "C" void hkaProcessFlyingColors(hkBool *);
extern hkBool HK_flyingcolors_animation;

namespace hkaPredictiveBlockCompression {

enum { CHANNELS = 16, FRAMES = 16 };

namespace ScalarDecoder {

static __forceinline void unpack(uint64_t &dst,
                                 const unsigned char *end) {
  unsigned char *p = reinterpret_cast<unsigned char *>(&dst);
  for (int i = 0; i < 8; ++i)
    p[i] = end[-1 - i];
}

static __forceinline short signExtend(short sample, int count) {
  int shift = 16 - count;
  return static_cast<short>(static_cast<unsigned>(sample) << shift) >> shift;
}

static __forceinline void decodePair(uint64_t &low, uint64_t &high,
                                     short *right) {
  int code = static_cast<int>(low);
  // The low nibble gives the width without the two guard bits.
  int width = code & 15;
  int count = width + 2;
  short first = static_cast<short>((code >> 2) & ~3);
  short second = static_cast<short>((code >> (width + 4)) * 4);
  short *left = right - 1;
  *left = signExtend(first, count);
  *right = signExtend(second, count);

  int used = count * 2;
  int64_t shiftCount = used;
  // A full word consumes 32 bits and needs all 32 mask bits.
  unsigned mask = (1u << (used & 31)) - 1u - ((used >> 5) & 1);
  uint64_t carry = high & mask;
  low = (carry << (64 - used)) | (low >> shiftCount);
  high >>= shiftCount;
}

static __forceinline void decodeSegment(const unsigned char *coded,
                                        short *decoded) {
  uint64_t high = 0, low = 0;
  unpack(high, coded - 8);
  unpack(low, coded);
  if (!HK_flyingcolors_animation) {
    hkaCheckKeycode();
    hkaProcessFlyingColors(&HK_flyingcolors_animation);
    if (!HK_flyingcolors_animation)
      return;
  }
  decodePair(low, high, decoded + 1);
  decodePair(low, high, decoded + 3);
  decodePair(low, high, decoded + 5);
  decodePair(low, high, decoded + 7);
}

static __forceinline void removeGuardBits(short *samples) {
  for (int i = 0; i < 8; ++i)
    samples[i] >>= 2;
}

static __forceinline const unsigned char *decodeChannel(
    const unsigned char *middle, int second, short *channeldata) {
  decodeSegment(middle, channeldata);
  const unsigned char *next = middle + second;
  decodeSegment(next, channeldata + 8);
  return next;
}

// src: PC_PDB_2019 0x142014960
const unsigned char *decodeAdjacentFrames(const unsigned char *data,
                                       int whichFrame, short *out) {
  const unsigned char *header = data;
  data += CHANNELS;
  short channeldata[FRAMES];
  for (int channel = 0; channel < CHANNELS; ++channel) {
    int second = *header;
    int first = (static_cast<unsigned>(second) >> 4) + 1;
    second = (second & 15) + 1;
    data = decodeChannel(data + first, second, channeldata);

    // Undo all three difference passes before removing the guard bits.
    for (int pass = 0; pass < 3; ++pass) {
      short sum = channeldata[0];
      sum += channeldata[1];
      channeldata[1] = sum;
      sum += channeldata[2];
      channeldata[2] = sum;
      sum += channeldata[3];
      channeldata[3] = sum;
      sum += channeldata[4];
      channeldata[4] = sum;
      sum += channeldata[5];
      channeldata[5] = sum;
      sum += channeldata[6];
      channeldata[6] = sum;
      sum += channeldata[7];
      channeldata[7] = sum;
      sum += channeldata[8];
      channeldata[8] = sum;
      sum += channeldata[9];
      channeldata[9] = sum;
      sum += channeldata[10];
      channeldata[10] = sum;
      sum += channeldata[11];
      channeldata[11] = sum;
      sum += channeldata[12];
      channeldata[12] = sum;
      sum += channeldata[13];
      channeldata[13] = sum;
      sum += channeldata[14];
      channeldata[14] = sum;
      sum += channeldata[15];
      channeldata[15] = sum;
    }
    removeGuardBits(channeldata);
    removeGuardBits(channeldata + 8);
    out[0] = channeldata[whichFrame];
    out[CHANNELS] = channeldata[whichFrame + 1];
    ++out;
    ++header;
  }
  return data;
}
} // namespace ScalarDecoder
} // namespace hkaPredictiveBlockCompression
}   // namespace f4m_142014960

// @f4 0x1420150d0
// hkaPredictiveBlockCompression::ScalarDecoder::decodeWholeBlock   hkapredictiveblockcompression.cpp:862
namespace f4m_1420150e0 {
extern "C" void hkaCheckKeycode();
extern "C" void hkaProcessFlyingColors(hkBool *);
extern hkBool HK_flyingcolors_animation;

namespace hkaPredictiveBlockCompression {

struct __declspec(align(16)) Block {
  enum { CHANNELS = 16, FRAMES = 16 };
  short data[CHANNELS][FRAMES];
};

namespace ScalarDecoder {

static __forceinline void unpack(uint64_t &dst,
                                 const unsigned char *end) {
  unsigned char *p = reinterpret_cast<unsigned char *>(&dst);
  for (int i = 0; i < 8; ++i)
    p[i] = end[-i - 1];
}

static __forceinline short signExtend(short sample, int count) {
  int shift = 16 - count;
  return static_cast<short>(static_cast<unsigned>(sample) << shift) >> shift;
}

static __forceinline void decodePair(uint64_t &low, uint64_t &high,
                                     short *right) {
  int code = static_cast<int>(low);
  // The low nibble gives the width without the two guard bits.
  int width = code & 15;
  int count = width + 2;
  short first = static_cast<short>((code >> 2) & ~3);
  short second = static_cast<short>((code >> (width + 4)) * 4);
  short *left = right - 1;
  *left = signExtend(first, count);
  *right = signExtend(second, count);

  int used = count * 2;
  int64_t shiftCount = used;
  // A full word consumes 32 bits and needs all 32 mask bits.
  unsigned mask = (1u << (used & 31)) - 1u - ((used >> 5) & 1);
  uint64_t carry = high & mask;
  low = (carry << (64 - used)) | (low >> shiftCount);
  high >>= shiftCount;
}

static __forceinline void decodeSegment(const unsigned char *coded,
                                        short *decoded) {
  uint64_t high = 0, low = 0;
  unpack(high, coded - 8);
  unpack(low, coded);
  if (!HK_flyingcolors_animation) {
    hkaCheckKeycode();
    hkaProcessFlyingColors(&HK_flyingcolors_animation);
    if (!HK_flyingcolors_animation)
      return;
  }
  decodePair(low, high, decoded + 1);
  decodePair(low, high, decoded + 3);
  decodePair(low, high, decoded + 5);
  decodePair(low, high, decoded + 7);
}

static __forceinline void removeGuardBits(short *samples) {
  for (int i = 0; i < 8; ++i)
    samples[i] >>= 2;
}

// src: PC_PDB_2019 0x1420150e0
const unsigned char *decodeWholeBlock(const unsigned char *data, Block *block) {
  const unsigned char *header = data;
  data += Block::CHANNELS;
  for (int row = 0; row < Block::CHANNELS; ++row) {
    short *samples = block->data[row];
    int second = *header;
    int first = (static_cast<unsigned>(second) >> 4) + 1;
    second = (second & 15) + 1;
    data += first;
    decodeSegment(data, samples);
    data += second;
    decodeSegment(data, samples + 8);

    // Undo the three difference passes before removing the guard bits.
    for (int pass = 0; pass < 3; ++pass) {
      for (int i = 0; i < 5; ++i) {
        short *p = samples + 3 * i;
        p[1] += p[0];
        p[2] += p[1];
        p[3] += p[2];
      }
    }
    removeGuardBits(samples);
    removeGuardBits(samples + 8);
    ++header;
  }
  return data;
}
} // namespace ScalarDecoder
} // namespace hkaPredictiveBlockCompression
}   // namespace f4m_1420150e0

// @f4 0x142015760
// hkaPredictiveBlockCompression::ScalarEncoder::encodeBlock   hkapredictiveblockcompression.cpp:259
namespace f4m_142015770 {
extern const char DAT_142c5e298[];
extern const char DAT_142ead510[];
extern const char DAT_142ead530[];
extern const char DAT_142ead550[];
extern const char DAT_142ead560[];
extern const char DAT_142ead570[];
extern hkError* hkSingleton_s_instance;

__declspec(noalias) void hkaPredictiveBlockCompression_ScalarEncoder_encodeTrackBlock(hkInt16* track, int nframes, hkUint8*& out, hkUint8& sizeByte);

namespace hkaPredictiveBlockCompression
{
    struct __declspec(align(16)) Block
    {
        enum { FRAMES = 16, CHANNELS = 16 };

        hkInt16 data[CHANNELS][FRAMES];
    };

    namespace ScalarEncoder
    {
        // src: PC_PDB_2019 0x142015770
        __declspec(safebuffers) hkUint8* encodeBlock(Block* data, int nframes, int nchannels, hkUint8* out) throw()
        {
            hkUint8* const start = out;

            {
                Block b = *data;

                int channel = 0;
                for (; channel < nchannels; ++channel)
                {
                    hkInt16* track = b.data[channel];
                    for (int frame = 0; frame < Block::FRAMES; ++frame)
                        track[frame] <<= 2;
                    for (int pass = 0; pass < 3; ++pass)
                        for (int frame = Block::FRAMES - 1; frame > 0; --frame)
                            track[frame] -= track[frame - 1];
                    for (int frame = 0; frame < Block::FRAMES; ++frame)
                        track[frame] >>= 2;
                }

                hkUint8* header = out;
                out += Block::CHANNELS;
                for (channel = 0; channel < nchannels; ++channel)
                    hkaPredictiveBlockCompression_ScalarEncoder_encodeTrackBlock(b.data[channel], nframes, out, header[channel]);

                for (; channel < Block::CHANNELS; ++channel)
                {
                    header[channel] = 0;
                    out[0] = 0;
                    out[1] = 0;
                    out += 2;
                }
            }

            hkSingleton_s_instance->sectionBegin(0x9832bf32, DAT_142ead510);

            {
                char reportBuf[512];
                hkErrStream ostr(reportBuf, sizeof(reportBuf));
                ostr << DAT_142c5e298 << nframes * nchannels << DAT_142ead530
                     << (int)(out - start) << DAT_142ead550
                     << (int)((out - start) * 100 / (2 * nframes * nchannels)) << DAT_142ead560;
                hkError::messageReport(-1, reportBuf, DAT_142ead570, 309);
            }

            hkSingleton_s_instance->sectionEnd();

            return out;
        }
    }
}
}   // namespace f4m_142015770

// @f4 0x142015a90
// hkaPredictiveBlockCompression::ScalarEncoder::fitsIn   hkapredictiveblockcompression.cpp:145
namespace f4m_142015aa0 {
bool hkaPredictiveBlockCompression_ScalarEncoder_fitsIn(int value, int numBits)
{
    if (numBits == 0)
    {
        return value == 0;
    }
    int shiftedValue = value >> (numBits - 1);
    return shiftedValue == -1 || shiftedValue == 0;
}
}   // namespace f4m_142015aa0

// @f4 0x142015ac0
// hkaPredictiveBlockCompression::ScalarEncoder::writeBits   hkapredictiveblockcompression.cpp:159
namespace f4m_142015ad0 {
// src: PC_PDB_2019 0x142015ad0
// hkaPredictiveBlockCompression::ScalarEncoder::writeBits
//
// Appends the low nbits of value to the bit stream at data/pos, most
// significant bits of the field written first.

namespace hkaPredictiveBlockCompression
{
    class ScalarEncoder
    {
    public:
        static void writeBits(unsigned char* data, int& pos, int value, int nbits);
    };
}

void hkaPredictiveBlockCompression::ScalarEncoder::writeBits(unsigned char* data, int& pos, int value, int nbits)
{
    // Finish the byte the stream is currently inside, if any.
    int offset = pos % 8;
    if (offset != 0)
    {
        int n = nbits;
        if (8 - offset < n)
            n = 8 - offset;

        nbits -= n;
        unsigned char mask = (unsigned char)((1 << (n & 31)) - ((n >> 5) & 1) - 1);
        data[pos / 8] |= (unsigned char)((value & mask) << offset);
        value >>= n;
        pos += n;
    }

    // Byte-aligned now: write the whole bytes of the field.
    int alignedBits = nbits / 8 * 8;
    int wholeBytes = alignedBits / 8;
    if (wholeBytes > 0)
    {
        unsigned long long left = (unsigned int)wholeBytes;
        nbits -= wholeBytes * 8;
        do
        {
            data[pos / 8] = (unsigned char)value;
            pos += 8;
            value >>= 8;
        }
        while (--left != 0);
    }

    // Partial trailing byte.
    if (nbits > 0)
    {
        unsigned char mask = (unsigned char)((1 << (nbits & 31)) - ((nbits >> 5) & 1) - 1);
        data[pos / 8] = (unsigned char)(value & mask);
        pos += nbits;
    }
}
}   // namespace f4m_142015ad0

// @f4 0x142015d40
// hkaPredictiveBlockCompression::ScalarEncoder::encodeTrackBlock   hkapredictiveblockcompression.cpp:237
namespace f4m_142015d50 {
uint32_t hkaPredictiveBlockCompression_ScalarEncoder_encodeSegment(const uint16_t* source, int count, char** output);

void hkaPredictiveBlockCompression_ScalarEncoder_encodeTrackBlock(const uint16_t* source, int count, char** output, uint8_t* result)
{
    uint32_t first;
    uint32_t second;
    if (count > 8)
    {
        first = hkaPredictiveBlockCompression_ScalarEncoder_encodeSegment(source, 8, output);
        second = hkaPredictiveBlockCompression_ScalarEncoder_encodeSegment(source + 8, count - 8, output);
    }
    else
    {
        first = hkaPredictiveBlockCompression_ScalarEncoder_encodeSegment(source, count, output);
        **output = 0;
        ++*output;
        second = 1;
    }
    uint8_t high = (uint8_t)(first - 1);
    uint8_t low = (uint8_t)(second - 1);
    *result = (uint8_t)((high << 4) | low);
}
}   // namespace f4m_142015d50

// @f4 0x142015e10
// hkaPredictiveBlockCompression::ScalarDecoder::decodeSegment   hkapredictiveblockcompression.cpp:795
namespace f4m_142015e20 {
extern unsigned char HK_flyingcolors_animation;
extern void hkaCheckKeycode_f();
extern void hkaProcessFlyingColors_f(unsigned char* flyingColors);

namespace hkaPredictiveBlockCompression
{

inline short signExtend(unsigned short value, int nbits)
{
    int shift = 16 - nbits;
    return (short)(value << shift) >> shift;
}

namespace ScalarDecoder
{

// src: PC_PDB_2019 0x142015e20
void decodeSegment(const unsigned char* coded, short* decoded)
{
    unsigned long long high = 0;
    unsigned long long low = 0;
    unsigned char* highBytes = (unsigned char*)&high;
    unsigned char* lowBytes = (unsigned char*)&low;

    highBytes[0] = coded[-9];
    highBytes[1] = coded[-10];
    highBytes[2] = coded[-11];
    highBytes[3] = coded[-12];
    highBytes[4] = coded[-13];
    highBytes[5] = coded[-14];
    highBytes[6] = coded[-15];
    highBytes[7] = coded[-16];
    lowBytes[0] = coded[-1];
    lowBytes[1] = coded[-2];
    lowBytes[2] = coded[-3];
    lowBytes[3] = coded[-4];
    lowBytes[4] = coded[-5];
    lowBytes[5] = coded[-6];
    lowBytes[6] = coded[-7];
    lowBytes[7] = coded[-8];

    if (HK_flyingcolors_animation != 0
        || (hkaCheckKeycode_f(), hkaProcessFlyingColors_f(&HK_flyingcolors_animation), HK_flyingcolors_animation != 0))
    {
        int n;
        int nbits;
        int used;

        n = (int)low & 0xF;
        nbits = n + 2;
        *decoded++ = signExtend((unsigned short)(((int)low >> 2) & 0xFFFC), nbits);
        *decoded++ = signExtend((unsigned short)(4 * (unsigned short)((int)low >> (n + 4))), nbits);
        used = nbits + nbits;
        low = (low >> (unsigned long long)used)
            | ((high & (unsigned long long)(unsigned int)((1 << (used & 0x1F)) - ((used >> 5) & 1) - 1)) << (64 - used));
        high >>= used;

        n = (int)low & 0xF;
        nbits = n + 2;
        *decoded++ = signExtend((unsigned short)(((int)low >> 2) & 0xFFFC), nbits);
        *decoded++ = signExtend((unsigned short)(4 * (unsigned short)((int)low >> (n + 4))), nbits);
        used = nbits + nbits;
        low = (low >> (unsigned long long)used)
            | ((high & (unsigned long long)(unsigned int)((1 << (used & 0x1F)) - ((used >> 5) & 1) - 1)) << (64 - used));
        high >>= used;

        n = (int)low & 0xF;
        nbits = n + 2;
        *decoded++ = signExtend((unsigned short)(((int)low >> 2) & 0xFFFC), nbits);
        *decoded++ = signExtend((unsigned short)(4 * (unsigned short)((int)low >> (n + 4))), nbits);
        used = nbits + nbits;
        low = (low >> (unsigned long long)used)
            | ((high & (unsigned long long)(unsigned int)((1 << (used & 0x1F)) - ((used >> 5) & 1) - 1)) << (64 - used));
        high >>= used;

        n = (int)low & 0xF;
        nbits = n + 2;
        *decoded++ = signExtend((unsigned short)(((int)low >> 2) & 0xFFFC), nbits);
        *decoded++ = signExtend((unsigned short)(4 * (unsigned short)((int)low >> (n + 4))), nbits);
    }
}

}
}
}   // namespace f4m_142015e20
