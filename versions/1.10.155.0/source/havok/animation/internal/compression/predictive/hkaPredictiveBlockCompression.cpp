
namespace hkaPredictiveBlockCompression { namespace ScalarDecoder { const unsigned char *decodeSingleFrame(const unsigned char *, int, short *); } }
namespace hkaPredictiveBlockCompression { namespace ScalarDecoder { const unsigned char *decodeAdjacentFrames(const unsigned char *, int, short *); } }

namespace hkaPredictiveBlockCompression {

const unsigned char *decodeSingleFrame(const unsigned char *apValue, int aiValue, short *apValue2) {
    return ScalarDecoder::decodeSingleFrame(apValue, aiValue, apValue2);
}

const unsigned char *decodeAdjacentFrames(const unsigned char *apValue, int aiValue, short *apValue2) {
    return ScalarDecoder::decodeAdjacentFrames(apValue, aiValue, apValue2);
}

}  // namespace hkaPredictiveBlockCompression
