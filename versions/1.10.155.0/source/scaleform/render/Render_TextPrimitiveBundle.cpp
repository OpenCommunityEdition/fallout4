#include "scaleform/render/render_queue.h"
#include "scaleform/render/render_textprimitivebundle.h"
#include "scaleform/render/render_textprimitivebundle.local.h"

namespace Scaleform { namespace Render {

void TextEmitBuffer::EndEmitting() {
    ClearItem();
}

void TextLayerPrimitive::ShuffleAndMergeVirtualBatches() {}

void TextPrimitiveBundle::InsertEntry(unsigned __int64 aiValue, BundleEntry *apBundleEntry) {
    Bundle::InsertEntry(aiValue, apBundleEntry);
}

}}  // namespace Scaleform::Render
