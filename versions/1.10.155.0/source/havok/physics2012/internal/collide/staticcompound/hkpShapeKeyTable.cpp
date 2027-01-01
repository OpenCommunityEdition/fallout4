#include "havok/physics2012/internal/collide/staticcompound/hkpshapekeytable.h"

namespace hkString { void memSet(void *, int, int); }

hkpShapeKeyTable::Block::Block() {
    hkString::memSet(this, -1, 252);
    m_next = 0;
}

hkpShapeKeyTable::hkpShapeKeyTable() : m_lists(0), m_occupancyBitField(0) {}

hkpShapeKeyTable::hkpShapeKeyTable(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) {}

hkpShapeKeyTable::~hkpShapeKeyTable() {
    clear();
}
