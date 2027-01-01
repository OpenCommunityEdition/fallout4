#pragma once

namespace Scaleform {

enum StatGroup {
    StatGroup_Renderer = 64,
    StatGroup_RenderGen = 128,
    StatGroup_GFxFontCache = 192,
    StatGroup_GFxMovieData = 256,
    StatGroup_GFxMovieView = 320,
    StatGroup_GFxRenderCache = 384,
    StatGroup_GFxPlayer = 448,
    StatGroup_GFxIME = 512,
    StatGroup_GFxAmp = 576,
    Stat_Image_Mem = 3,
    Stat_String_Mem,
    Stat_Debug_Mem,
    Stat_DebugHUD_Mem,
    Stat_DebugTracker_Mem,
    Stat_StatBag_Mem,
};

enum HeapId {
    HeapId_Global = 1,
    HeapId_MovieDef,
    HeapId_MovieView,
    HeapId_MovieData,
    HeapId_Images,
    HeapId_OtherHeaps,
    HeapId_HUDHeaps,
    HeapId_Video,
};

}  // namespace Scaleform
