#pragma once
#include "scaleform/render/render_types2d.h"

namespace Scaleform {
namespace Render {

// A twip, the unit of Flash files, is 1/20 of a pixel.
template <class T>
inline T TwipsToPixels(T x) { return T(x / 20); }
template <class T>
inline T PixelsToTwips(T x) { return T(x * 20); }

template <>
inline float TwipsToPixels<float>(float x) { return x * 0.05f; }
template <>
inline double TwipsToPixels<double>(double x) { return x * 0.05; }

inline Rect<float> TwipsToPixels(const Rect<float> &r) {
    return Rect<float>(TwipsToPixels(r.x1), TwipsToPixels(r.y1), TwipsToPixels(r.x2), TwipsToPixels(r.y2));
}

inline Rect<float> PixelsToTwips(const Rect<float> &r) {
    return Rect<float>(PixelsToTwips(r.x1), PixelsToTwips(r.y1), PixelsToTwips(r.x2), PixelsToTwips(r.y2));
}

// The nearest whole number of twips.
template <class T>
inline int RoundTwips(T x) {
    return x > 0 ? (int)(x + 0.5) : (int)(x - 0.5);
}

}  // namespace Render
}  // namespace Scaleform
