#pragma once

struct FloodEntry {
    FloodEntry(unsigned int, unsigned int);
    FloodEntry();
    unsigned int m_particleIndex;
    unsigned int m_depth;
};

struct OrderingData {
    unsigned int m_linkIndex;
    unsigned int m_distance;
};
