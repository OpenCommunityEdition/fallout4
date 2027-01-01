#pragma once

inline hknpStepInput::hknpStepInput() {
    m_deltaTime = 1.0f / 30.0f;
    m_stepLocalStreamAllocator = 0;
    m_numCpuThreads = 0;
    m_numSpuThreads = 0;
}
