#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/buffer/hclbufferlayout.h"

extern hkClass hclBufferLayoutClass;
extern hkClass hclBufferLayoutBufferElementClass;
extern hkClass hclBufferLayoutSlotClass;

const hkClass &hclBufferLayout::BufferElement::staticClass() {
    return hclBufferLayoutBufferElementClass;
}

const hkClass &hclBufferLayout::Slot::staticClass() {
    return hclBufferLayoutSlotClass;
}

const hkClass &hclBufferLayout::staticClass() {
    return hclBufferLayoutClass;
}
