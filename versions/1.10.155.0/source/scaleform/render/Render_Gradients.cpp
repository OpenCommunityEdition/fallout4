#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_gradients.h"
#include "scaleform/render/render_gradients.local.h"

namespace Scaleform { namespace Render {

GradientData::~GradientData() {
    if (pRecords)
        Memory::pGlobalHeap->Free(pRecords);
}

GradientRamp::ColorType::ColorType(unsigned short ausValue, unsigned short ausValue2, unsigned short ausValue3, unsigned short ausValue4) :
                                   r(ausValue), g(ausValue2), b(ausValue3), a(ausValue4) {}

unsigned short GradientRamp::applyGammaDir(unsigned char aucValue, float afValue) {
    return static_cast<unsigned short>(static_cast<__int64>(floorf(powf(static_cast<float>(aucValue) / 255.0f,
        afValue) * 65535.0f + 0.5f)));
}

unsigned char GradientRamp::applyGammaInv(unsigned short ausValue, float afValue) {
    return static_cast<unsigned char>(static_cast<__int64>(floorf(powf(static_cast<float>(ausValue) / 65535.0f, afValue) * 255.0f + 0.5f)));
}

}}  // namespace Scaleform::Render
