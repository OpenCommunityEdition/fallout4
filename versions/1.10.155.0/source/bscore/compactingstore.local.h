#pragma once
#include "bscore/compactingstore.h"

namespace CompactingStore { class NoopMoveCallback; }

namespace CompactingStore {

class NoopMoveCallback : public CompactingStore::MoveCallback {
public:
    virtual void operator()(void *, const void *, unsigned __int64);
    static CompactingStore::NoopMoveCallback instance;
};

}  // namespace CompactingStore
