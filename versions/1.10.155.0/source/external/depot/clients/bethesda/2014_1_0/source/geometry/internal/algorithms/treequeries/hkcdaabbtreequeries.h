#pragma once

class hkAabb;
class hkSimdFloat32;
class hkVector4f;

class hkcdAabbTreeQueries {
public:
    class RaycastCollector {
    public:
        virtual ~RaycastCollector();
        virtual unsigned int processLeaf(unsigned int, const hkAabb &, hkSimdFloat32 &) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        RaycastCollector();
    };
    class AabbCollector {
    public:
        virtual ~AabbCollector();
        virtual unsigned int processLeaf(unsigned int, const hkAabb &) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        AabbCollector();
    };
    class ClosestPointCollector {
    public:
        virtual ~ClosestPointCollector();
        virtual hkSimdFloat32 processLeaf(unsigned int, const hkAabb &, const hkVector4f &, hkVector4f &, const hkSimdFloat32 &) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ClosestPointCollector();
    };
    class AllPairsCollector {
    public:
        virtual ~AllPairsCollector();
        virtual void processPair(unsigned int, const hkAabb &, unsigned int, const hkAabb &) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        AllPairsCollector();
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
