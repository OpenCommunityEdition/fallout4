#pragma once

template <class T>
struct hkMultiMapOperations {
    static unsigned int hash(T key, unsigned int mod);
    static void invalidate(T & key);
    static unsigned int isValid(T key);
    static unsigned int equal(T key0, T key1);
};
