#pragma once

class hkbContext;
class hkbHandle;

class hkbHandleUtils {
public:
    static bool getHandleOnSkeleton(const hkbContext &, const char *, hkbHandle &);
};
