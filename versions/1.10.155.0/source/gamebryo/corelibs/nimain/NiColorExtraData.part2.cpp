#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <new>

// @f4 0x141bd0d60
// NiColorExtraData::CreateClone   nicolorextradata.cpp:50
namespace f4m_141bd0d70 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
}

class NiColorA
{
public:
    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    float r;
    float g;
    float b;
    float a;
};

// Opaque black (0, 0, 0, 1); the real symbol name is not in the map.
extern const NiColorA NiColorA_BLACK;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf(); // inferred name

    long uiRefCount;
};

class NiNode;
class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;
class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    // Intervening virtual entries in the NiObject interface (not used here).
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();
    void CopyMembers(NiExtraData* pkDest, NiCloningProcess& kCloning);

    BSFixedString m_kName;
};

class NiColorExtraData : public NiExtraData
{
public:
    NiColorExtraData() { m_kColorA = NiColorA_BLACK; }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    NiColorA m_kColorA;
};

// src: PC_PDB_2019 0x141bd0d70
NiObject* NiColorExtraData::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x3c), false, 0, 0);
    NiColorExtraData* pkClone = new NiColorExtraData;
    CopyMembers(pkClone, kCloning);
    pkClone->m_kColorA = m_kColorA;
    return pkClone;
}
}   // namespace f4m_141bd0d70

// @f4 0x141bd0f90
// NiColorExtraData::CreateObject   nicolorextradata.cpp:64
namespace f4m_141bd0fa0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern __declspec(thread) unsigned int etMemContextS;

class MemoryManager
{
public:
    // The engine heap lives in a static buffer that is constructed on first use.
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// Sets the thread's memory context for the lifetime of the object.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    unsigned int uiPrevious;
};

class NiMemObject
{
public:
    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

class NiColorA
{
public:
    NiColorA(float afR = 0.0f, float afG = 0.0f, float afB = 0.0f, float afA = 0.0f) : r(afR), g(afG), b(afB), a(afA) {}

    float r;
    float g;
    float b;
    float a;
};

extern NiColorA NiColorA_BLACK;

class NiRefObject : public NiMemObject
{
public:
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();

    void* m_kName;
};

class NiColorExtraData : public NiExtraData
{
public:
    NiColorExtraData() { m_kColorA = NiColorA_BLACK; }

    static NiObject* CreateObject();

    NiColorA m_kColorA;
};

// src: PC_PDB_2019 0x141bd0fa0
NiObject* NiColorExtraData::CreateObject()
{
    ScopedMemoryContext kContext(0x3c);
    return new NiColorExtraData;
}
}   // namespace f4m_141bd0fa0
