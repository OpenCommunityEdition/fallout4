#include "f4_common.h"


// @f4 0x140f5d610
// ActorKnowledge::RequestDetectionState   actorknowledge.cpp:180
namespace f4m_140f5d620 {
// Returns the request's cached result (+0x28), asking the manager in pDetectionManager (DetectionManager_QueueDetectionRequest) to refresh it
// when there is none, or when the request has no fixed time (+0x4c == -FLT_MAX) and the result is older than the
// minimum age for this kind (fPriorityThresholds[kind].minAge). A result older than the kind's maximum age is not
// returned. Real names unknown.

struct Time140f5d620
{
    Time140f5d620() {}
    Time140f5d620(float value) : seconds(value) {}

    float seconds;
};

struct AgeLimits140f5d620
{
    float minAge;   // 00
    float maxAge;   // 04
};

struct Result140f5d620
{
    char unk00[0x48];
    Time140f5d620 time;   // 48
};

struct Request140f5d620;
struct Manager140f5d620
{
    void DetectionManager_QueueDetectionRequest(Request140f5d620* request, Time140f5d620 now);
};

extern float AITimer_fTimer;                    // current time
extern const float DAT_142c4b1f4;              // -FLT_MAX: no fixed time
extern AgeLimits140f5d620 fPriorityThresholds[];     // per-kind age limits
extern Manager140f5d620* pDetectionManager;

struct Request140f5d620
{
    Result140f5d620* GetResult(int kind);

    char unk00[0x28];
    Result140f5d620* result;   // 28
    char unk30[0x4c - 0x30];
    float fixedTime;           // 4c
};

Result140f5d620* Request140f5d620::GetResult(int kind)
{
    Result140f5d620* current = result;
    float now = AITimer_fTimer;
    if (current) {
        if (fixedTime != DAT_142c4b1f4)
            return current;
        Time140f5d620 stamp = current->time;
        float age = now - stamp.seconds;
        if (age > fPriorityThresholds[kind].maxAge)
            current = 0;
        else if (!(age > fPriorityThresholds[kind].minAge))
            return current;
    }
    pDetectionManager->DetectionManager_QueueDetectionRequest(this, Time140f5d620(now));
    return current;
}
}   // namespace f4m_140f5d620

// @f4 0x140f5dac0
// ActorKnowledge::InitLoadGame   actorknowledge.cpp:354
namespace f4m_140f5dad0 {
extern float DAT_142c4b1f4;
extern void* pDetectionManager;

void DetectionManager_QueueDetectionRequest(void* arg0, void* arg1, int arg2);

void ActorKnowledge_InitLoadGame(float* object)
{
    if (DAT_142c4b1f4 != object[19])
    {
        int previous = *(int*)&object[19];
        void* self = object;
        *(int*)&object[19] = 0xff7fffff;
        DetectionManager_QueueDetectionRequest(pDetectionManager, self, previous);
    }
}
}   // namespace f4m_140f5dad0
