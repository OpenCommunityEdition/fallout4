#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1409e0520
// ViewCaster::TargetPositionIsWithinCommandCone   viewcaster.cpp:1050
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1409e0530 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
namespace ni {
	inline float NiAbs(float fVal) {
		return fVal < 0.0f ? -fVal : fVal;
	}
}

// src: PC_PDB_2019 0x1409e0530

class Actor {
public:
	float GetLooking() const;
};

class PlayerCharacter : public Actor {
};

struct PlayerCamera {
	unsigned char pad0[0x194];
	float fYaw;
};

class CombatUtilities {
public:
	static NiPoint3 GetAngleToProjectedPoint(NiPoint3, NiPoint3);
};

class ViewCaster {
public:
	bool TargetPositionIsWithinCommandCone(const NiPoint3& arCameraPos, const NiPoint3& arTargetPosition);
};

extern PlayerCharacter* pPlayer;
extern PlayerCamera* DAT_1458ceb28;
extern float DAT_142c49dd8;
extern float DAT_142c49ddc;
extern const float TWOPI;
extern const float DAT_143758e80;
extern float DEG_1;

bool ViewCaster_TargetPositionIsWithinCommandCone(ViewCaster*, const NiPoint3& arCameraPos, const NiPoint3& arTargetPosition) {
	NiPoint3 rot = CombatUtilities::GetAngleToProjectedPoint(arCameraPos, arTargetPosition);
	float fLooking = pPlayer->GetLooking();
	rot.x -= fLooking;
	rot.z -= DAT_1458ceb28->fYaw;
	if (rot.z > DAT_142c49dd8)
		rot.z -= TWOPI;
	else if (rot.z >= DAT_142c49ddc) {
	} else {
		rot.z += TWOPI;
	}
	float fConeAngle = DEG_1 * DAT_143758e80;
	rot.x = ni::NiAbs(rot.x);
	rot.z = ni::NiAbs(rot.z);
	return !(rot.x > fConeAngle) && !(rot.z > fConeAngle);
}
}   // namespace f4m_1409e0530
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
