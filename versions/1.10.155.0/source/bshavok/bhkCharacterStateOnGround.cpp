#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141e15850
// bhkCharacterStateOnGround::bhkCharacterStateOnGround   bhkcharacterstateonground.cpp:21
namespace f4m_141e15860 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned char u10;
};
extern void* DAT_142e9a578[];

Object* bhkCharacterStateOnGround_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 1;
	apThis->pVtable = DAT_142e9a578;
	return apThis;
}
}   // namespace f4m_141e15860

// @f4 0x141e15870
// bhkCharacterStateOnGround::getType   bhkcharacterstateonground.cpp:25
namespace f4m_141e15880 {
class bhkCharacterStateOnGround;

int bhkCharacterStateOnGround_getType(const bhkCharacterStateOnGround*)
{
    return 0;
}
}   // namespace f4m_141e15880

// @f4 0x141e160b0
// bhkCharacterStateOnGround::`scalar deleting destructor'
namespace f4m_141e160c0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateOnGround; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateOnGround(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e160c0

// @f4 0x142b147f0
// `anonymous namespace'::`dynamic initializer for 'bUseUnsupportedCastS''   bhkcharacterstateonground.cpp:32
namespace f4m_142b14800 {
extern __declspec(thread) uint32_t etMemContextS;

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Register(void* object);
};

extern StaticObjectRegistry* SettingT_pCollection;
extern char DAT_143863718[];
void SettingT_InitCollection();
void destroy_bUseUnsupportedCastS();
int atexit_f(void (*func)());

// src: reasoned name (static initializer: registers an entry under a scoped thread context, then queues its cleanup)
void RegisterStaticEntry_143863718()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143863718);
    etMemContextS = savedContext;
    atexit_f(destroy_bUseUnsupportedCastS);
}
}   // namespace f4m_142b14800

// @f4 0x142b14850
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b14860 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142b14860

// @f4 0x142b14950
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b14960 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f; // three consecutive floats (a vector)
extern float DAT_146577284;
extern float DAT_146577288;

// Start-up initialiser: fills a three-component vector with one value.
void bhkConvert_init_vBS2HkScaleSC()
{
    float value = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = value;
    DAT_146577284 = value;
    DAT_146577288 = value;
}
}   // namespace f4m_142b14960

// @f4 0x142c00950
// `anonymous namespace'::`dynamic atexit destructor for 'bUseUnsupportedCastS''
namespace f4m_142c00960 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143863718;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseUnsupportedCast:HAVOK" (the key of the setting at DAT_143863718)
void DestroyINISetting_bUseUnsupportedCast_HAVOK()
{
	DAT_143863718 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143863718));
	Setting_dtor(&DAT_143863718);
}
}   // namespace f4m_142c00960

// @f4 0x142c00990
// `anonymous namespace'::`dynamic atexit destructor for 'fUnsupportCastLengthS''
namespace f4m_142c009a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143863748;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fUnsupportCastLength:HAVOK" (the key of the setting at DAT_143863748)
void DestroyINISetting_fUnsupportCastLength_HAVOK()
{
	DAT_143863748 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143863748));
	Setting_dtor(&DAT_143863748);
}
}   // namespace f4m_142c009a0

// @f4 0x142c009d0
// `anonymous namespace'::`dynamic atexit destructor for 'fUnsupportedGravMultS''
namespace f4m_142c009e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143863730;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fUnsupportedGravMult:HAVOK" (the key of the setting at DAT_143863730)
void DestroyINISetting_fUnsupportedGravMult_HAVOK()
{
	DAT_143863730 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143863730));
	Setting_dtor(&DAT_143863730);
}
}   // namespace f4m_142c009e0
