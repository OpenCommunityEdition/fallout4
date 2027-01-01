#include "bsshader/bsshaderaccumulator.h"
#include "game/debug/debugtextpages/debugtextrenderer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace DrawWorld { BSShaderAccumulator *Q1stPersonAccum(); }
namespace DrawWorld { BSShaderAccumulator *QWorldAccum(); }

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextRenderer, "Renderer")

DebugTextRenderer::DebugTextRenderer(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

BSShaderAccumulator *DebugTextRenderer::GetAccumForPage(unsigned int auiIndex) {
    switch (auiIndex) {
    case 1:
        return DrawWorld::QWorldAccum();
    case 4:
        return DrawWorld::Q1stPersonAccum();
    case 5:
        return DrawWorld::Q1stPersonAccum();
    }
    return nullptr;
}
