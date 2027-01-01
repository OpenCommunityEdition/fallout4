#pragma once

class hkMemoryAllocator;
struct hkResult;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator &, void *, int, int);
    static void _reserveMore(hkMemoryAllocator &, void *, int);
    static void _reduce(hkMemoryAllocator &, void *, int, char *, int);
};
