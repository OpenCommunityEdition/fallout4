#pragma once

class hkMT19937RandomGenerator;

class hkMT19937RandomGenerator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hkMT19937RandomGenerator(const hkMT19937RandomGenerator &);
public:
    hkMT19937RandomGenerator();
    ~hkMT19937RandomGenerator();
    void initialize(unsigned int);
    unsigned int getRand();
protected:
    void generateNumbers();
private:
    hkMT19937RandomGenerator & operator=(const hkMT19937RandomGenerator &);
protected:
    unsigned short m_index;  // 0x0
    unsigned int * m_state;  // 0x8
};
