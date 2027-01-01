#pragma once

inline hkJob::hkJob(hkJobType type, unsigned int subType, unsigned short size, hkJobSpuType spuType)
    : m_jobSubType(static_cast<unsigned char>(subType)), m_jobType(type), m_jobSpuType(spuType), m_size(size), m_threadAffinity(-1) {}
