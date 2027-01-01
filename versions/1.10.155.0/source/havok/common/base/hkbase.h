#pragma once

// Selects the placement new of the containers, whatever operators the class itself declares.
struct hkPlacementNewArg;

inline void *operator new(unsigned __int64, hkPlacementNewArg *p) {
    return p;
}

inline void operator delete(void *, hkPlacementNewArg *) {}
