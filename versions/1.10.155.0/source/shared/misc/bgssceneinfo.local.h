#pragma once
#include "gamebryo/corelibs/nimain/nitmap.h"

class NiTexture;

namespace {

struct TextureTrack {
    static NiTMap<NiTexture *, bool> &QTextureTracker();
};

}  // namespace
