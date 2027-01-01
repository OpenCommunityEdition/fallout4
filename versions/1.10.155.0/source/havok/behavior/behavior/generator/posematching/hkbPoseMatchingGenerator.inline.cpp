// The inline functions and templates of headers that the original's compiler wrote out for hkbPoseMatchingGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaPoseMatchingUtility;
class __declspec(dllexport) hkbPoseMatchingGenerator;

#include "havok/animation/animation/rig/hkaposematchingutility.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggenerator.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkEnum<hkbPoseMatchingGenerator::Mode, signed char>::hkEnum(hkbPoseMatchingGenerator::Mode);
template hkBool hkEnum<hkbPoseMatchingGenerator::Mode, signed char>::operator==(hkbPoseMatchingGenerator::Mode) const;
