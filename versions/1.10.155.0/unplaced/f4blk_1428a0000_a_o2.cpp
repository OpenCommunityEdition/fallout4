#include "f4_common.h"
#include <new>


// 1.10.163: 0x1428aa720
namespace f4m_1428aa720 {
namespace Umbra {

template <class T>
static inline const T& minRef(const T& a, const T& b)
{
    return a <= b ? a : b;
}

// Divides `itemCount` items across `taskCount` workers in chunks of `granularity`,
// writing the starting item index and item count for `taskIndex`.
// src: reasoned from Umbra callers (0x1428a6be0, 0x1428b2b90, 0x1428b3560, 0x1428b5920) and alphabetical link order between ReceiverMaskCuller::addAABB (0x1428aa260) and OcclusionBuffer::combine (0x1428abff0)
void calculateTaskRange(int taskIndex, int taskCount, int itemCount, int granularity, int* outStart, int* outCount)
{
    if (itemCount == 0 || taskCount == 0) {
        *outStart = 0;
        *outCount = 0;
        return;
    }

    int tail = itemCount % granularity;
    int alignedTotal = itemCount - tail;
    int rawPerTask = alignedTotal / taskCount;
    int rem = rawPerTask % granularity;
    int basePerTask = rem ? rawPerTask - rem : rawPerTask;
    int leftover = alignedTotal - basePerTask * taskCount;
    int extraTasks = leftover / granularity;

    *outStart = basePerTask * taskIndex;
    *outCount = basePerTask;
    *outStart += minRef(taskIndex, extraTasks) * granularity;
    if (taskIndex < extraTasks)
        *outCount += granularity;

    if (basePerTask == 0) {
        if (taskIndex == minRef(extraTasks, taskCount - 1))
            *outCount += tail;
    } else if (taskIndex == taskCount - 1) {
        *outCount += tail;
    }

    if (*outCount == 0)
        *outStart = 0;
}

}  // namespace Umbra
}   // namespace f4m_1428aa720
