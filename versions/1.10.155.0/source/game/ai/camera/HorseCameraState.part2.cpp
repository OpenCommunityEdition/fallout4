#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac3ef0
// `dynamic initializer for 'fHorseMaxAngleBeforeTurn_G''   horsecamerastate.cpp:39
namespace f4m_142ac3f00 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fHorseMaxAngleBeforeTurn_G();
extern "C" uint8_t fHorseMaxAngleBeforeTurn_G_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ac3f00() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fHorseMaxAngleBeforeTurn_G_f);
    etMemContextS = prev;
    atexit_f(destroy_fHorseMaxAngleBeforeTurn_G);
}
}   // namespace f4m_142ac3f00

// @f4 0x142ac3f80
// `dynamic initializer for 'fHorseMaxUpwardPitch''   horsecamerastate.cpp:42
namespace f4m_142ac3f90 {
// src: PC_PDB_2019 0x142ac3f90: fHorseMaxUpwardPitch. One definition, two functions: its dynamic initializer 0x142ac3f90 and its atexit
// destructor 0x142bef080.
SettingT<GameSettingCollection> fHorseMaxUpwardPitch("fHorseMaxUpwardPitch", 25.0f);
}   // namespace f4m_142ac3f90

// @f4 0x142ac4010
// `dynamic initializer for 'fOverShoulderHorseAddY_G''   horsecamerastate.cpp:32
namespace f4m_142ac4020 {
// src: PC_PDB_2019 0x142ac4020: fOverShoulderHorseAddY_G. One definition, two functions: its dynamic initializer 0x142ac4020 and its atexit
// destructor 0x142bef0c0.
SettingT<INISettingCollection> fOverShoulderHorseAddY_G("fOverShoulderHorseAddY:Camera", -300.0f);
}   // namespace f4m_142ac4020

// @f4 0x142ac4080
// `dynamic initializer for 'fOverShoulderHorsePosX_G''   horsecamerastate.cpp:30
namespace f4m_142ac4090 {
// src: PC_PDB_2019 0x142ac4090: fOverShoulderHorsePosX_G. One definition, two functions: its dynamic initializer 0x142ac4090 and its atexit
// destructor 0x142bef100.
SettingT<INISettingCollection> fOverShoulderHorsePosX_G("fOverShoulderHorsePosX:Camera", 0.0f);
}   // namespace f4m_142ac4090

// @f4 0x142ac40f0
// `dynamic initializer for 'fOverShoulderHorsePosZ_G''   horsecamerastate.cpp:31
namespace f4m_142ac4100 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fOverShoulderHorsePosZ_G();
extern "C" uint8_t fOverShoulderHorsePosZ_G_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ac4100() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fOverShoulderHorsePosZ_G_f);
    etMemContextS = prev;
    atexit_f(destroy_fOverShoulderHorsePosZ_G);
}
}   // namespace f4m_142ac4100

// @f4 0x142ac4160
// `dynamic initializer for 'fOverShoulderRangedMountedAddY_G''   horsecamerastate.cpp:35
namespace f4m_142ac4170 {
// src: PC_PDB_2019 0x142ac4170: fOverShoulderRangedMountedAddY_G. One definition, two functions: its dynamic initializer 0x142ac4170 and its atexit
// destructor 0x142bef180.
SettingT<GameSettingCollection> fOverShoulderRangedMountedAddY_G("fOverShoulderRangedMountedAddY", -150.0f);
}   // namespace f4m_142ac4170

// @f4 0x142ac41d0
// `dynamic initializer for 'fOverShoulderRangedMountedPosX_G''   horsecamerastate.cpp:33
namespace f4m_142ac41e0 {
// src: PC_PDB_2019 0x142ac41e0: fOverShoulderRangedMountedPosX_G. One definition, two functions: its dynamic initializer 0x142ac41e0 and its atexit
// destructor 0x142bef1c0.
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosX_G("fOverShoulderRangedMountedPosX", 0.0f);
}   // namespace f4m_142ac41e0

// @f4 0x142ac4240
// `dynamic initializer for 'fOverShoulderRangedMountedPosZ_G''   horsecamerastate.cpp:34
namespace f4m_142ac4250 {
// src: PC_PDB_2019 0x142ac4250: fOverShoulderRangedMountedPosZ_G. One definition, two functions: its dynamic initializer 0x142ac4250 and its atexit
// destructor 0x142bef200.
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosZ_G("fOverShoulderRangedMountedPosZ", 90.0f);
}   // namespace f4m_142ac4250
