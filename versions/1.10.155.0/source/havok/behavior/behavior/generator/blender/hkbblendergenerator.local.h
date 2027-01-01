#pragma once

class hkbBlenderGeneratorChild;

struct LessThan {
    bool operator()(short, short);
    hkbBlenderGeneratorChild ** m_children;  // 0x0
};
