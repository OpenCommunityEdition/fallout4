#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c65720
// NiPSysMeshUpdateModifier::IsEqual   nipsysmeshupdatemodifier.cpp:208
namespace f4m_141c65730 {
// NiPSysMeshUpdateModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches and both hold the same number of equal meshes.
struct NiMeshArray
{
	void* vtbl;           // +0x00
	NiObject** data;      // +0x08
	uint16_t capacity;    // +0x10
	uint16_t size;        // +0x12

	uint16_t GetSize() const { return size; }
	NiObject* GetAt(unsigned int i) const { return i < size ? data[i] : 0; }
};

struct NiPSysMeshUpdateModifier
{
	char pad00[0x30];
	NiMeshArray meshes;   // +0x30
};

bool NiPSysModifier_IsEqual(NiPSysMeshUpdateModifier* self, NiPSysMeshUpdateModifier* other);

bool NiPSysMeshUpdateModifier_IsEqual(NiPSysMeshUpdateModifier* self, NiPSysMeshUpdateModifier* other)
{
	if (!NiPSysModifier_IsEqual(self, other))
		return false;
	if (self->meshes.GetSize() != other->meshes.GetSize())
		return false;
	for (unsigned int i = 0; i < self->meshes.GetSize(); ++i) {
		NiObject* mine = self->meshes.data[i];
		NiObject* theirs = other->meshes.GetAt(i);
		if (mine) {
			if (!theirs || !mine->IsEqual(theirs))
				return false;
		} else if (theirs)
			return false;
	}
	return true;
}
}   // namespace f4m_141c65730

// @f4 0x141c65cf0
// NiPSysMeshUpdateModifier::ProcessClone   nipsysmeshupdatemodifier.cpp:132
namespace f4m_141c65d00 {
uint64_t NiPSysModifier_ProcessClone();
class DispatchInterface141c65d00_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void NiPSysMeshUpdateModifier_ProcessClone(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult211 = NiPSysModifier_ProcessClone();
    const uint16_t value281 = *reinterpret_cast<const uint16_t*>(arg1 + 0x42);
    uint64_t loopValue1 = callResult211;
    uint32_t loopValue2 = 0;
    if (!(static_cast<uint16_t>(0) >= value281)) {
        for (;;) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
            loopValue1 = value341;
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(loopValue1 + (static_cast<uint64_t>(loopValue2) * 8));
            if (!(value381 == 0)) {
                const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value381);
                loopValue1 = value471;
                const uint64_t callResult531 = reinterpret_cast<DispatchInterface141c65d00_35*>(value381)->Invoke(arg2);
                loopValue1 = callResult531;
            }
            const uint16_t value591 = *reinterpret_cast<const uint16_t*>(arg1 + 0x42);
            loopValue1 = static_cast<uint64_t>(static_cast<uint32_t>(value591));
            loopValue2 = (loopValue2 + 1);
            if (!(loopValue2 < static_cast<uint32_t>(loopValue1))) {
                break;
            }
        }
    }
}
}   // namespace f4m_141c65d00

// @f4 0x142af2bf0
// `dynamic initializer for 'NiPSysMeshUpdateModifier::ms_RTTI''   nipsysmeshupdatemodifier.cpp:22
namespace f4m_142af2c00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysMeshUpdateModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysMeshUpdateModifier type by name.  src: STRING "NiPSysMeshUpdateModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysMeshUpdateModifier_ms_RTTI, "NiPSysMeshUpdateModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af2c00
