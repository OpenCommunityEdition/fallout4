#include "f4_common.h"
#include <math.h>

// @f4 0x141af40e0
// `anonymous namespace'::MonitorAPO::Process   bsxaudio2audio.cpp:135
namespace f4m_141af40f0 {
// The input/output buffer description of an audio processing object.
struct ProcessBuffer
{
    const float* buffer;
    uint32_t flags;
    uint32_t validFrameCount;
};

// src: RTTI (MonitorAPO, an audio processing object; slot 10 of its vtable is Process)
struct MonitorAPO
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    int32_t unk24;
    int32_t unk28;
    int32_t unk2C;
    uint32_t channelCount;
    float peak;
    float decay;

    void MonitorAPO_Process(uint32_t inputCount, const ProcessBuffer* inputs, uint32_t outputCount, ProcessBuffer* outputs,
                       int32_t enabled);
};

// Tracks the peak magnitude of the valid input samples; the stored peak falls off
// by the decay factor and drops to zero once it is under 0.001.
void MonitorAPO::MonitorAPO_Process(uint32_t inputCount, const ProcessBuffer* inputs, uint32_t outputCount,
                               ProcessBuffer* outputs, int32_t enabled)
{
    float current = 0.0f;
    if (enabled && inputCount && inputs && inputs->flags == 1)
    {
        const float* samples = inputs->buffer;
        uint32_t sampleCount = inputs->validFrameCount * channelCount;
        for (uint32_t i = 0; i < sampleCount; ++i)
        {
            float magnitude = fabsf(*samples);
            current = current > magnitude ? current : magnitude;
            ++samples;
        }
    }
    float decayed = decay * peak;
    if (!(decayed >= 0.001f))
        decayed = 0.0f;
    peak = current > decayed ? current : decayed;
}
}   // namespace f4m_141af40f0
