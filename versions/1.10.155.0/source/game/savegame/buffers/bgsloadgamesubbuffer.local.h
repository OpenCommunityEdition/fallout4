#pragma once
#include "game/savegame/bgssaveloaddefines.h"

class BGSLoadGameSubBuffer;
class TESForm;

namespace `anonymous-namespace' {

struct QueuedSubBufferClearFunctor {
    void operator()(TESForm *, BGSLoadGameSubBuffer);
};

struct QueuedSubBufferLoadFunctor {
private:
    QueuedSubBufferLoadFunctor(const `anonymous-namespace'::QueuedSubBufferLoadFunctor &);
public:
    QueuedSubBufferLoadFunctor(QUEUED_SUB_BUFFER_TYPE);
    void operator()(TESForm *, BGSLoadGameSubBuffer) const;
private:
    const `anonymous-namespace'::QueuedSubBufferLoadFunctor & operator=(const `anonymous-namespace'::QueuedSubBufferLoadFunctor &);
    QUEUED_SUB_BUFFER_TYPE eType;  // 0x0
};

}  // namespace `anonymous-namespace'
