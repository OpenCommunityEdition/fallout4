#include "f4_common.h"
#include "BSExtraData.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14005a590
// hknpAction::operator delete   hknpaction.h:33
namespace f4m_14005a590 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005a590 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005a590 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpAction_op_delete(uint64_t a2);
};

void Cls14005a590::hknpAction_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14005a590* tgt = *(DispatchTarget_14005a590**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005a590

// @f4 0x14005a5e0
// hknpUnaryAction::operator delete   hknpaction.h:81
namespace f4m_14005a5e0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005a5e0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005a5e0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpUnaryAction_op_delete(uint64_t a2);
};

void Cls14005a5e0::hknpUnaryAction_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14005a5e0* tgt = *(DispatchTarget_14005a5e0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005a5e0

// @f4 0x14005b4f0
// hknpUnaryAction::getBodies   hknpaction.h:95
namespace f4m_14005b4f0 {
class hknpBodyId
{
public:
    unsigned int m_value;
};

class hknpAction
{
public:
    virtual ~hknpAction();

    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
};

class hknpUnaryAction : public hknpAction
{
public:
    hknpBodyId m_bodyId;

    virtual void getBodies(hknpBodyId const*& bodiesOut, int& numBodiesOut) const;
};

// src: PC_PDB_2019 0x14005b4f0
void hknpUnaryAction::getBodies(hknpBodyId const*& bodiesOut, int& numBodiesOut) const
{
    bodiesOut = &m_bodyId;
    numBodiesOut = 1;
}
}   // namespace f4m_14005b4f0

// @f4 0x14005b660
// hknpAction::onActionAdded   hknpaction.h:58
namespace f4m_14005b660 {
class hknpActionManager;

class hknpAction
{
public:
    virtual void onActionAdded(hknpActionManager* manager);
};

// src: PC_PDB_2019 0x14005b660
void hknpAction::onActionAdded(hknpActionManager* manager)
{
}
}   // namespace f4m_14005b660

// @f4 0x14005b670
// hknpAction::onActionRemoved   hknpaction.h:61
namespace f4m_14005b670 {
class hknpActionManager;

class hknpAction {
public:
    virtual void __stdcall onActionRemoved(hknpActionManager* manager);
};

// src: PC_PDB_2019 0x14005b670
void __stdcall hknpAction::onActionRemoved(hknpActionManager* manager) {}
}   // namespace f4m_14005b670

// @f4 0x14005b680
// hknpAction::onWorldShifted   hknpaction.h:65
namespace f4m_14005b680 {
class hkVector4f;

class hknpAction
{
public:
    virtual void onWorldShifted(hkVector4f const& offset);
};

// src: PC_PDB_2019 0x14005b680
void hknpAction::onWorldShifted(hkVector4f const& offset)
{
}
}   // namespace f4m_14005b680

// @f4 0x14005b690
// hknpAction::removeBody   hknpaction.h:51
namespace f4m_14005b690 {
struct hknpBodyId
{
    unsigned int m_uiId;   // 0x00
};

class hknpAction
{
public:
    virtual void removeBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x14005b690
void hknpAction::removeBody(hknpBodyId bodyId)
{
}
}   // namespace f4m_14005b690
