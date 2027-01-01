#pragma once
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"


namespace {

struct CacheInfo {
    struct CompareBodyIds {
        unsigned int operator()(const CacheInfo &, const CacheInfo &);
    };
    int m_linkIndex;
    hknpBodyIdPair m_bodyPair;
    const void *m_data;
};

}  // namespace
