#pragma once
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"


namespace `anonymous-namespace' {

struct CacheInfo {
    struct CompareBodyIds {
        unsigned int operator()(const `anonymous-namespace'::CacheInfo &, const `anonymous-namespace'::CacheInfo &);
    };
    int m_linkIndex;  // 0x0
    hknpBodyIdPair m_bodyPair;  // 0x4
    const void * m_data;  // 0x10
};

}  // namespace `anonymous-namespace'
