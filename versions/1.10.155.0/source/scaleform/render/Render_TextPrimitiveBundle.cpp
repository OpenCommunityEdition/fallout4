#include "scaleform/render/render_bundle.h"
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

SKI_TextPrimitive::SKI_TextPrimitive() : SortKeyInterface(SortKey_Text, 0x2000) {}

}}  // namespace Scaleform::Render
