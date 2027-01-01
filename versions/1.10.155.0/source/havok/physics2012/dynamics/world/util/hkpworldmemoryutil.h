#pragma once

class hkpWorld;

class hkpWorldMemoryUtil {
public:
    static void watchHeapMemory(hkpWorld *);
    static void checkMemoryForIntegration(hkpWorld *);
    static void tryToRecoverFromMemoryErrors(hkpWorld *);
private:
    static void repeatCollideAndToiHandling(hkpWorld *);
};
