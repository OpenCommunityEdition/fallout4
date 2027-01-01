#pragma once

class FutRefCountedC;

class FutRefCountedC {
public:
    virtual ~FutRefCountedC();
private:
    FutRefCountedC(const FutRefCountedC &);
public:
    FutRefCountedC();
    void addRef();
    void release();
protected:
    bool isShared() const;
private:
    FutRefCountedC & operator=(const FutRefCountedC &);
    int m_refCnt;  // 0x8
};
