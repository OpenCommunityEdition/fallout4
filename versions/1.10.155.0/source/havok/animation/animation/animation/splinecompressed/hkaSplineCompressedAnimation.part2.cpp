#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141ec3d80
// hkaSplineCompressedAnimation::TrackCompressionParams::isOk   hkasplinecompressedanimation.cpp:46
namespace f4m_141ec3d90 {
extern hkBool hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization(int);
extern hkBool hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_2(int);
extern float hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy(int);
extern float hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_2(int);
extern int hkError_messageWarning(int, const char *, const char *, int);
extern const char DAT_142e9d3c0[], DAT_142e9d450[], DAT_142e9d490[],
    DAT_142e9d510[], DAT_142e9d590[];
class hkaSplineCompressedAnimation {
public:
  class TrackCompressionParams {
  public:
    float m_rotationTolerance, m_translationTolerance, m_scaleTolerance,
        m_floatingTolerance;
    unsigned short m_rotationDegree, m_translationDegree, m_scaleDegree,
        m_floatingDegree;
    unsigned char m_rotationQuantizationType, m_translationQuantizationType,
        m_scaleQuantizationType, m_floatQuantizationType;
    hkBool isOk() const;
  };
};
// src: PC_PDB_2019 0x141ec3d90
hkBool hkaSplineCompressedAnimation::TrackCompressionParams::isOk() const {
  const int translationQuantization = m_translationQuantizationType;
  bool quantization = hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization(translationQuantization) &&
                      hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_2(m_rotationQuantizationType) &&
                      hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization(m_scaleQuantizationType) &&
                      hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization(m_floatQuantizationType);
  const float translationTolerance = m_translationTolerance;
  bool tolerances = translationTolerance >= 0 && !(m_rotationTolerance < 0) &&
                    !(m_scaleTolerance < 0) && !(m_floatingTolerance < 0);
  if (!(translationTolerance >= hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy(translationQuantization))) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << DAT_142e9d3c0;
    hkError_messageWarning(0xabba5a61, assertBuf, DAT_142e9d450, 77);
  }
  if (m_scaleTolerance < hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy(m_scaleQuantizationType)) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << DAT_142e9d490;
    hkError_messageWarning(0xabba5a62, assertBuf, DAT_142e9d450, 82);
  }
  if (m_floatingTolerance < hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy(m_floatQuantizationType)) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << DAT_142e9d510;
    hkError_messageWarning(0xabba5a63, assertBuf, DAT_142e9d450, 87);
  }
  if (m_rotationTolerance <
      hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_2(m_rotationQuantizationType) * 0.16260162f) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << DAT_142e9d590;
    hkError_messageWarning(0xabba5a64, assertBuf, DAT_142e9d450, 98);
  }
  return quantization && tolerances;
}
}   // namespace f4m_141ec3d90
