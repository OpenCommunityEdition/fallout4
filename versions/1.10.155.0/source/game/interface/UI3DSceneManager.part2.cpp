#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acf4f0
// `dynamic initializer for 'UI3DSceneManager::fBookLight2DiffuseColorB''   ui3dscenemanager.cpp:47
namespace f4m_142acf500 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2DiffuseColorB;

void SettingT_InitCollection();
void DestroyINISetting_fBookLight2DiffuseColorB_Interface();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBookLight2DiffuseColorB()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&UI3DSceneManager_fBookLight2DiffuseColorB);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fBookLight2DiffuseColorB_Interface);
}
}   // namespace f4m_142acf500

// @f4 0x142acf560
// `dynamic initializer for 'UI3DSceneManager::fBookLight2DiffuseColorG''   ui3dscenemanager.cpp:46
namespace f4m_142acf570 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLight2DiffuseColorG();
extern "C" uint8_t UI3DSceneManager_fBookLight2DiffuseColorG[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf570() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLight2DiffuseColorG);
    etMemContextS = prev;
    atexit_f(destroy_fBookLight2DiffuseColorG);
}
}   // namespace f4m_142acf570

// @f4 0x142acf5d0
// `dynamic initializer for 'UI3DSceneManager::fBookLight2DiffuseColorR''   ui3dscenemanager.cpp:45
namespace f4m_142acf5e0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLight2DiffuseColorR();
extern "C" uint8_t UI3DSceneManager_fBookLight2DiffuseColorR[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf5e0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLight2DiffuseColorR);
    etMemContextS = prev;
    atexit_f(destroy_fBookLight2DiffuseColorR);
}
}   // namespace f4m_142acf5e0

// @f4 0x142acf640
// `dynamic initializer for 'UI3DSceneManager::fBookLight2DimmerValue''   ui3dscenemanager.cpp:49
namespace f4m_142acf650 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2DimmerValue;

void SettingT_InitCollection();
void DestroyINISetting_fBookLight2DimmerValue_Interface();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBookLight2DimmerValue()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&UI3DSceneManager_fBookLight2DimmerValue);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fBookLight2DimmerValue_Interface);
}
}   // namespace f4m_142acf650

// @f4 0x142acf6b0
// `dynamic initializer for 'UI3DSceneManager::fBookLight2Radius''   ui3dscenemanager.cpp:48
namespace f4m_142acf6c0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLight2Radius();
extern "C" uint8_t UI3DSceneManager_fBookLight2Radius[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf6c0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLight2Radius);
    etMemContextS = prev;
    atexit_f(destroy_fBookLight2Radius);
}
}   // namespace f4m_142acf6c0

// @f4 0x142acf720
// `dynamic initializer for 'UI3DSceneManager::fBookLight2X''   ui3dscenemanager.cpp:42
namespace f4m_142acf730 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2X;

void SettingT_InitCollection();
void DestroyINISetting_fBookLight2X_Interface();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBookLight2X()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&UI3DSceneManager_fBookLight2X);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fBookLight2X_Interface);
}
}   // namespace f4m_142acf730

// @f4 0x142acf790
// `dynamic initializer for 'UI3DSceneManager::fBookLight2Y''   ui3dscenemanager.cpp:43
namespace f4m_142acf7a0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLight2Y();
extern "C" uint8_t UI3DSceneManager_fBookLight2Y[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf7a0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLight2Y);
    etMemContextS = prev;
    atexit_f(destroy_fBookLight2Y);
}
}   // namespace f4m_142acf7a0

// @f4 0x142acf800
// `dynamic initializer for 'UI3DSceneManager::fBookLight2Z''   ui3dscenemanager.cpp:44
namespace f4m_142acf810 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2Z;

void SettingT_InitCollection();
void DestroyINISetting_fBookLight2Z_Interface();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBookLight2Z()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&UI3DSceneManager_fBookLight2Z);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fBookLight2Z_Interface);
}
}   // namespace f4m_142acf810

// @f4 0x142acf8e0
// `dynamic initializer for 'UI3DSceneManager::fBookLightDiffuseColorG''   ui3dscenemanager.cpp:37
namespace f4m_142acf8f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLightDiffuseColorG();
extern "C" uint8_t UI3DSceneManager_fBookLightDiffuseColorG[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf8f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLightDiffuseColorG);
    etMemContextS = prev;
    atexit_f(destroy_fBookLightDiffuseColorG);
}
}   // namespace f4m_142acf8f0

// @f4 0x142acf950
// `dynamic initializer for 'UI3DSceneManager::fBookLightDiffuseColorR''   ui3dscenemanager.cpp:36
namespace f4m_142acf960 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLightDiffuseColorR();
extern "C" uint8_t UI3DSceneManager_fBookLightDiffuseColorR[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf960() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLightDiffuseColorR);
    etMemContextS = prev;
    atexit_f(destroy_fBookLightDiffuseColorR);
}
}   // namespace f4m_142acf960
