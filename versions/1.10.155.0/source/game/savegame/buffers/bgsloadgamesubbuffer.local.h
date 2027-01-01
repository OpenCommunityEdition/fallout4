#pragma once
#include "game/savegame/bgssaveloaddefines.h"

class BGSLoadGameSubBuffer;
class TESForm;

namespace {

struct QueuedSubBufferClearFunctor {
    void operator()(TESForm *, BGSLoadGameSubBuffer);
};

struct QueuedSubBufferLoadFunctor {
private:
    QueuedSubBufferLoadFunctor(const QueuedSubBufferLoadFunctor &);
public:
    QueuedSubBufferLoadFunctor(QUEUED_SUB_BUFFER_TYPE);
    void operator()(TESForm *, BGSLoadGameSubBuffer) const;
private:
    const QueuedSubBufferLoadFunctor & operator=(const QueuedSubBufferLoadFunctor &);
    QUEUED_SUB_BUFFER_TYPE eType;  // 0x0
};

}  // namespace
