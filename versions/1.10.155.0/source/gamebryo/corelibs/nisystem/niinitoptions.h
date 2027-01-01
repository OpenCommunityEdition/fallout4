#pragma once

class NiAllocator;

class NiInitOptions {
public:
    NiInitOptions(NiAllocator * pkAllocator);
    NiInitOptions();
    ~NiInitOptions();
    NiAllocator * GetAllocator() const;
private:
    NiAllocator * m_pkAllocator;  // 0x0
    bool m_bAllocatedInternally;  // 0x8
};
