#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x141f6fb80
// hkpCallbackConstraintMotor::clone   hkpcallbackconstraintmotor.cpp:23
namespace f4m_141f6fb90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject(const hkReferencedObject&) { m_sizeAndRef = 0xffff0001; }
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    static void operator delete(void* p, size_t nbytes);
    union {
        uint32_t m_sizeAndRef;
        struct { int16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
class hkpConstraintMotor : public hkReferencedObject {
public:
    virtual ~hkpConstraintMotor() {}
    virtual hkpConstraintMotor* clone() const;
    signed char m_type;   // 10
};
class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    virtual ~hkpLimitedForceConstraintMotor() {}
    float m_minForce;   // 18
    float m_maxForce;   // 1c
};
class hkpCallbackConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    virtual ~hkpCallbackConstraintMotor() {}
    virtual hkpConstraintMotor* clone() const;
    void (*m_callbackFunc)();   // 20
    uint32_t m_callbackType;    // 28
    uint64_t m_userData0;       // 30
    uint64_t m_userData1;       // 38
    uint64_t m_userData2;       // 40
};

// src: PC_PDB_2019 0x141f6fb90
hkpConstraintMotor* hkpCallbackConstraintMotor::clone() const {
    hkpCallbackConstraintMotor* m = new hkpCallbackConstraintMotor(*this);
    return m;
}
}   // namespace f4m_141f6fb90
