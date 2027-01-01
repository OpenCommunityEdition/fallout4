#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140f8c360
// AnimationGraph::AnimationGraph   animationgraph.cpp:20
namespace f4m_140f8c370 {
extern void* DAT_145ac72f8;

void* AnimationGraph_ctor(void* object)
{
    DAT_145ac72f8 = object;
    return object;
}
}   // namespace f4m_140f8c370

// @f4 0x140f8c3a0
// AnimationGraph::ProcessEvent   animationgraph.cpp:29
namespace f4m_140f8c3b0 {
// The thing being consulted: every owner carries one inline at +0x48, and a question put to it
// is answered by whichever handler that entry installs at +0x08 of its own table.
class Entry
{
public:
    virtual bool unknown0();
    virtual bool matches(const void* subject);
};

// Whose entry does the asking.
class Owner
{
public:
    char unknown00[0x48];
    Entry entry;
};

// What the caller is working through: the owner to ask, and the thing to ask it about, held
// inline from +0x28.
class Request
{
public:
    char unknown00[0x8];
    Owner* owner;
    char unknown10[0x18];
    uint64_t subject;
};

// AnimationGraph_ProcessEvent  // src: unknown
//
// A request that names no owner has no answer to give. The caller's own identity, which arrives
// ahead of the request, does not enter into the answer.
bool AnimationGraph_ProcessEvent(void* context, Request* request)
{
    Owner* owner = request->owner;

    if (owner != 0) {
        return owner->entry.matches(&request->subject);
    }

    return false;
}
}   // namespace f4m_140f8c3b0
