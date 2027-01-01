#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140311560
// TESEffectShader::CreateEffectShaderData   teseffectshader.cpp:428
namespace f4m_140311570 {
extern __declspec(thread) unsigned etMemContextS;

struct ScopedMemoryContext {
  unsigned previous;
  explicit ScopedMemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~ScopedMemoryContext() { etMemContextS = previous; }
};

class NiAVObject;
class NiTexture;

struct Slot {
  void *p;
  unsigned __int64 n;
  Slot() : p(0), n(3) {}
};

struct Scale3 {
  float x, y, z;
  Scale3() : x(1.0f), y(1.0f), z(1.0f) {}
};

class BSEffectShaderData {
public:
  long uiRefCount;
  void *p08, *p10, *p18;
  Slot slot;
  void *p30, *p38, *p40;
  unsigned u48;
  Scale3 fillScale;
  float f58, f5c;
  Scale3 rimScale;
  float f6c;
  unsigned u70, u74, u78, u7c, u80;

  BSEffectShaderData()
      : uiRefCount(0), p08(0), p10(0), p18(0), p30(0), p38(0), p40(0), u48(0),
        f58(0.0f), f5c(0.0f), f6c(0.0f), u70(6), u74(7), u78(1), u7c(0), u80(0) {}
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
};

class TESEffectShader {
public:
  BSEffectShaderData *CreateEffectShaderData(NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex, NiTexture *apPaletteTex);
  void ResetEffectShaderData(BSEffectShaderData &arData, NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex, NiTexture *apPaletteTex);
};

// src: PC_PDB_2019 0x140311570
BSEffectShaderData *TESEffectShader::CreateEffectShaderData(NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex, NiTexture *apPaletteTex) {
  ScopedMemoryContext scope(0x5c);
  BSEffectShaderData *pData = new BSEffectShaderData();
  pData->IncRefCount();
  ResetEffectShaderData(*pData, apObject, apTex, apBlockOutTex, apPaletteTex);
  return pData;
}
}   // namespace f4m_140311570

// @f4 0x142b63cb0
// `anonymous namespace'::`dynamic atexit destructor for 'sEffectShaderFactory''
namespace f4m_142b63cc0 {
// Destroys the global ConcreteFormFactory<TESEffectShader, 88>: clears the factory slot of form type 88 (0x58), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b63cc0 {
public:
    virtual ~FormFactoryBase_142b63cc0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESEffectShader;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b63cc0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESEffectShader (form type 88).
extern ConcreteFormFactory<TESEffectShader, 88> sEffectShaderFactory_f;

// Destroys the global factory at shutdown.
void destroy_sEffectShaderFactory()
{
    sEffectShaderFactory_f.ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory();
}
}   // namespace f4m_142b63cc0
