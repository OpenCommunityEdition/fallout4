#pragma once

class NiAllocator;

class NiInitOptions {
public:
    NiInitOptions(NiAllocator *pkAllocator);
    NiInitOptions();
    ~NiInitOptions();
    NiAllocator *GetAllocator() const;
private:
    NiAllocator *m_pkAllocator;
    bool m_bAllocatedInternally;
};
