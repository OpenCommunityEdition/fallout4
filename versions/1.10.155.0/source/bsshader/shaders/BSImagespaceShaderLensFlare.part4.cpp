#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x142818500
// BSLensFlareSpriteRenderData::StartTextureLoad   bsimagespaceshaderlensflare.cpp:75
namespace f4m_142818510 {
struct Object_142818510 {
    char pad00[0x38];
    char name[8];     // 38
    char target[8];   // 40
};
const char* BSFixedString_QString(void* name);
void BSTextureDB_Request(const char* name, void* target, bool a, void* b, uint32_t c, uint32_t d, bool e, bool f, bool g);

// Runs BSTextureDB_Request for the object's name and target.
void BSLensFlareSpriteRenderData_StartTextureLoad(Object_142818510* object)
{
    BSTextureDB_Request(BSFixedString_QString(object->name), object->target, true, 0, 0, 0, false, true, false);
}
}   // namespace f4m_142818510

// @f4 0x142819500
// BSImagespaceShaderLensFlare::SetupStaticParameters   bsimagespaceshaderlensflare.cpp:189
namespace f4m_142819510 {
extern "C" void ImageSpaceEffect_SetTexture(void* self, int a, void* b, int c);

extern "C" void BSImagespaceShaderLensFlare_SetupStaticParameters(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    ImageSpaceEffect_SetTexture(p + 0x118, 0, p + 0x2D0, 0);
    ImageSpaceEffect_SetTexture(p + 0x118, 2, p + 0x320, 0);
}
}   // namespace f4m_142819510

// @f4 0x14281a480
// BSImagespaceShaderLensFlareVisibility::SetupGeometry   bsimagespaceshaderlensflare.cpp:656
namespace f4m_14281a490 {
class BSImagespaceShaderLensFlareVisibility;

void BSImagespaceShaderLensFlareVisibility_SetupGeometry(BSImagespaceShaderLensFlareVisibility*)
{
}
}   // namespace f4m_14281a490

// @f4 0x14281a490
// BSImagespaceShaderLensFlareVisibility::RestoreGeometry   bsimagespaceshaderlensflare.cpp:661
namespace f4m_14281a4a0 {
class BSRenderPass;

class BSImagespaceShaderLensFlareVisibility {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderLensFlareVisibility::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace f4m_14281a4a0

// @f4 0x142b4b6a0
// `dynamic initializer for 'bLensFlare''   bsimagespaceshaderlensflare.cpp:35
namespace f4m_142b4b6b0 {
// The thread-local memory-context id the CRT guards around collection updates.
extern __declspec(thread) unsigned int etMemContextS;

// The preference-setting collection: its ensure-singleton helper, the singleton pointer,
// the setting object being registered, and the setting's atexit destructor.
void SettingT_InitCollection();
extern void* SettingT_pCollection;
extern unsigned char bLensFlare_f[];
void destroy_bLensFlare();
int atexit_f(void (*fp)());

// The collection stand-in: the second dispatch-table slot adds a setting object.
struct PrefCollection {
    virtual void v0();
    virtual void Add(void* setting);
};

// Registers the static preference setting: the thread's memory context is guarded while the
// collection ensures its singleton and takes the setting, then the destructor is handed to
// atexit so the registration survives until the module unloads.
// src: STRING "bLensFlare:ImageSpace" (the setting's key, read from the object this registers)
int InitINIPrefSetting_bLensFlare_ImageSpace() {
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((PrefCollection*)SettingT_pCollection)->Add(bLensFlare_f);
    etMemContextS = uiSaved;
    return atexit_f(destroy_bLensFlare);
}
}   // namespace f4m_142b4b6b0

// @f4 0x142c09080
// `dynamic atexit destructor for 'bLensFlare''
namespace f4m_142c09090 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection;
extern void* bLensFlare_f;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bLensFlare:ImageSpace" (the key of the setting at bLensFlare_f)
void DestroyINIPrefSetting_bLensFlare_ImageSpace()
{
	bLensFlare_f = DAT_142c556f0;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bLensFlare_f));
	Setting_dtor(&bLensFlare_f);
}
}   // namespace f4m_142c09090
