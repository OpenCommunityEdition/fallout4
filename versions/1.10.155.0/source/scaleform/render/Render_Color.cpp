#include "scaleform/render/render_color.h"

namespace Scaleform { namespace Render {

void Color::SetHSI(int aiValue, int aiValue2, int aiValue3) {
    SetHSI(static_cast<float>(aiValue) / 360.0f, static_cast<float>(aiValue2) / 255.0f, static_cast<float>(aiValue3) / 255.0f);
}

void Color::GetHSI(int *apValue, int *apValue2, int *apValue3) const {
    float fValue;
    float fValue2;
    float fValue3;
    GetHSI(&fValue, &fValue2, &fValue3);
    *apValue = static_cast<int>(fValue * 360.0f);
    *apValue2 = static_cast<int>(fValue2 * 255.0f);
    *apValue3 = static_cast<int>(fValue3 * 255.0f);
}

void Color::SetHSI(float afValue, float afValue2, float afValue3) {
    double dValue;
    double dValue2;
    double dValue3;
    ConvertHSIToRGB(static_cast<double>(afValue), static_cast<double>(afValue2), static_cast<double>(afValue3), &dValue, &dValue2,
        &dValue3);
    Channels.Red = static_cast<unsigned char>(static_cast<__int64>(static_cast<float>(dValue) * 255.0f));
    Channels.Green = static_cast<unsigned char>(static_cast<__int64>(static_cast<float>(dValue2) * 255.0f));
    Channels.Blue = static_cast<unsigned char>(static_cast<__int64>(static_cast<float>(dValue3) * 255.0f));
}

}}  // namespace Scaleform::Render
