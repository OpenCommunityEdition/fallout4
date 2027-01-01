#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSSpinLock.h"

// @f4 0x141cdf880
// BSTestObjects::CreateSphere   bstestobjects.cpp:428
namespace f4m_141cdf890 {
class NiColorA
{
public:
	float r, g, b, a;
};

extern const NiColorA NiColorA_WHITE; // the default sphere colour

class NiAVObject;
class NiNode;

class BSShaderUtil
{
public:
	static NiNode* GenerateSphere(float afRadius, NiColorA aColor1, NiColorA aColor2, int aiSlices, int aiStacks);
};

class BSTestObjects
{
public:
	static NiAVObject* CreateSphere(float afRadius, unsigned short aiSlices, unsigned short aiStacks, const NiColorA* apColor);
};

// src: PC_PDB_2019 0x141cdf890 (BSMain/BSTestObjects.cpp)
NiAVObject* BSTestObjects::CreateSphere(float afRadius, unsigned short aiSlices, unsigned short aiStacks, const NiColorA* apColor)
{
	const NiColorA& color = apColor ? *apColor : NiColorA_WHITE;
	return (NiAVObject*)BSShaderUtil::GenerateSphere(afRadius, color, color, aiSlices, aiStacks);
}
}   // namespace f4m_141cdf890
