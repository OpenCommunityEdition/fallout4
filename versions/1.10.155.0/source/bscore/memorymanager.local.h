#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

namespace MemoryManagement { class PMPEventSource; struct PMPEvent; }

namespace MemoryManagement {

class PMPEventSource : public BSTEventSource<MemoryManagement::PMPEvent>, public BSTSingletonImplicit<MemoryManagement::PMPEventSource> {
public:
    PMPEventSource();
    ~PMPEventSource();
};

}  // namespace MemoryManagement
