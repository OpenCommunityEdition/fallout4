#pragma once

class hkOstream;
struct hkTaskGraph;

class hkTaskGraphUtil {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void printGraph(const hkTaskGraph &, hkOstream &);
};
