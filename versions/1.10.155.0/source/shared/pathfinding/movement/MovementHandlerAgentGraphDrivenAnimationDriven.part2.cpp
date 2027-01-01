#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x140282d80
// MovementHandlerAgentGraphDrivenAnimationDriven::UpdateSmallDelta   movementhandleragentgraphdrivenanimationdriven.cpp:118
namespace f4m_140282d90 {
class NiRefObject {
public:
	virtual void Destructor();
	virtual void DeleteThis();
	volatile long m_uiRefCount;

	void DecRefCount() {
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

class TESObjectREFRBase {
public:
	virtual void V0();
	unsigned char raw[0x18];
};

class TESObjectREFR : public TESObjectREFRBase, public NiRefObject {};

template <class T>
class NiPointer {
public:
	T* m_pObject;

	NiPointer() : m_pObject(0) {}
};

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
	unsigned int bits;
};

template <class T, class Handle>
class BSPointerHandle {
public:
	Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& arHandle, NiPointer<T>& arPointer);
};

namespace AnimationSystemUtils {
	bool IsActiveGraphInTransition(const TESObjectREFR& arRefr);
}

struct MovementInterfaceId;
extern MovementInterfaceId IMovementMotionDrivenControl_TypeString;

struct MovementHandlerUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta {
	float angles[4];
	float translation[4];
	float speed;
};

struct MovementHandlerAgentUpdateDataSmallDelta {
	MovementHandlerUpdateDataSmallDelta& rUpdateData;
	MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

class AnimationGraphControl {
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual bool IsControlled() const;
	virtual void V7();
	virtual void SetDriven(bool abDriven);
};

class IMovementControllerRegisterInterface {
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual AnimationGraphControl* QueryInterface(MovementInterfaceId& arId);
};

class MovementDriver {
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual float GetCurrentSpeed();
	virtual void V6();
	virtual void V7();
	virtual void ApplyTranslation(float* apTranslation);
	virtual void WriteOutput(MovementHandlerOutputDataSmallDelta& arOutput);
};

class MovementAgent {
public:
	virtual void V0();
	unsigned int unk08;
	MovementDriver* driver;
};

class IMovementHandlerAgent {
public:
	virtual void V0();
	virtual void V1();
	virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {};

// src: PC_PDB_2019 0x140282d90
class MovementHandlerAgentGraphDrivenAnimationDriven : public MovementHandlerAgent {
public:
	struct StateData {
		int state;
	};

	virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

	StateData State;
	IMovementControllerRegisterInterface* pRegisterInterface;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRefr;
};

void MovementHandlerAgentGraphDrivenAnimationDriven::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData) {
	AnimationGraphControl* control = pRegisterInterface ? pRegisterInterface->QueryInterface(IMovementMotionDrivenControl_TypeString) : 0;
	if (State.state == 1) {
		NiPointer<TESObjectREFR> sprefr;
		BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRefr, sprefr);
		TESObjectREFR* refr = sprefr.m_pObject;
		struct ReferenceGuard {
			TESObjectREFR& object;
			~ReferenceGuard() { object.DecRefCount(); }
		};
		if (refr) {
			ReferenceGuard reference = { *refr };
			if (!AnimationSystemUtils::IsActiveGraphInTransition(*refr)) {
				if (control) {
					control->SetDriven(true);
					State.state = 2;
				} else {
					State.state = 0;
				}
			}
		}
	}
	driver->WriteOutput(arUpdateData.rOutputDataSoFar);
	arUpdateData.rOutputDataSoFar.speed = driver->GetCurrentSpeed();
	if (!control || !control->IsControlled())
		driver->ApplyTranslation(arUpdateData.rOutputDataSoFar.translation);
}
}   // namespace f4m_140282d90

// @f4 0x1429bea10
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven''   movementhandleragentgraphdrivenanimationdriven.cpp:26
namespace f4m_1429bea20 {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementAgent {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_1458e1af0;
extern BSFixedString typeString;
extern void* DAT_1458e1ae0;
extern const void* DAT_142c691d8;
extern const void* DAT_142c69218;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance();
bool BSTScatterTableKernel_SetAt(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven>.
// src: PC_PDB_2019 0x1429bea20
int InitMovementHandlerAgentGraphDrivenAnimationDrivenCreator_1429bea20() {
    {
        if ((DAT_1458e1af0 & 1) == 0) {
            DAT_1458e1af0 |= 1;
            new (&typeString) BSFixedString("Graph Driven Animation Driven Handler Agent");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_1458e1ae0 = const_cast<void*>(static_cast<const void*>(&DAT_142c691d8));
        void* creator = &DAT_1458e1ae0;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_1458e1ae0 = const_cast<void*>(static_cast<const void*>(&DAT_142c69218));
        MovementAgent::RegisterSaveType(131, typeString);
    }
    return atexit(destroy_autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven);
}
}   // namespace f4m_1429bea20
