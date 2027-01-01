#pragma once
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_hairliner.h"
#include "scaleform/render/render_stroker.h"
#include "scaleform/render/render_strokeraa.h"
#include "scaleform/render/render_tessdefs.h"
#include "scaleform/render/render_tessellator.h"

namespace Scaleform { class MemoryHeap; }

namespace Scaleform {

namespace Render {

struct MeshGenerator {
    MeshGenerator(Scaleform::MemoryHeap *);
    void Clear() {
        mTess.Clear();
        mStroker.Clear();
        mStrokeSorter.Clear();
        mHairliner.Clear();
        mStrokerAA.Clear();
        Heap1.ClearAndRelease();
        Heap2.ClearAndRelease();
        Heap3.ClearAndRelease();
        Heap4.ClearAndRelease();
    }
    Scaleform::Render::LinearHeap Heap1;  // 0x0
    Scaleform::Render::LinearHeap Heap2;  // 0x28
    Scaleform::Render::LinearHeap Heap3;  // 0x50
    Scaleform::Render::LinearHeap Heap4;  // 0x78
    Scaleform::Render::Tessellator mTess;  // 0xa0
    Scaleform::Render::Stroker mStroker;  // 0x608
    Scaleform::Render::StrokeSorter mStrokeSorter;  // 0x660
    Scaleform::Render::Hairliner mHairliner;  // 0x730
    Scaleform::Render::StrokerAA mStrokerAA;  // 0x9d0
};

struct StrokeGenerator {
    StrokeGenerator(Scaleform::MemoryHeap *);
    void Clear();
    Scaleform::Render::LinearHeap Heap1;  // 0x0
    Scaleform::Render::LinearHeap Heap2;  // 0x28
    Scaleform::Render::Stroker mStroker;  // 0x50
    Scaleform::Render::StrokeSorter mStrokeSorter;  // 0xa8
    Scaleform::Render::VertexPath mPath;  // 0x178
};

}  // namespace Render

}  // namespace Scaleform
