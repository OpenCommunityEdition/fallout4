#pragma once

class hkpShape;

class hkpShapeDepthUtil {
public:
    static unsigned char getShapeDepth(const hkpShape *);
    static unsigned char s_defaultMinimumChildDepth;
};
