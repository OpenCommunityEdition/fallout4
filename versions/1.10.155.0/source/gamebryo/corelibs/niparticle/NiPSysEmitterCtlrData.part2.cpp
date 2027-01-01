#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141c6ff30
// NiPSysEmitterCtlrData::~NiPSysEmitterCtlrData   nipsysemitterctlrdata.cpp:38
namespace f4m_141c6ff40 {
// src: reasoned NiPSysEmitterCtlrData dtor
extern long NiRefObject_ms_uiObjects;
typedef void (*DeleteKeysFn)(void*);
extern DeleteKeysFn NiAnimationKey_ms_deletes[];
class NiRefObject {
public:
  virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
  unsigned int m_uiRefCount;
};
class NiObject : public NiRefObject {
public:
  virtual ~NiObject() {}
};
class NiPSysEmitterCtlrData : public NiObject {
public:
  virtual ~NiPSysEmitterCtlrData();
  unsigned int m_uiNumBirthRateKeys;
  void* m_pkBirthRateKeys;
  int m_eBirthRateKeyType;
  unsigned char m_ucBirthRateSize;
  unsigned int m_uiNumEmitterActiveKeys;
  void* m_pkEmitterActiveKeys;
  int m_eEmitterActiveKeyType;
  unsigned char m_ucEmitterActiveSize;
};
NiPSysEmitterCtlrData::~NiPSysEmitterCtlrData()
{
  if (m_pkBirthRateKeys)
    NiAnimationKey_ms_deletes[m_eBirthRateKeyType](m_pkBirthRateKeys);
  if (m_pkEmitterActiveKeys)
    NiAnimationKey_ms_deletes[30 + m_eEmitterActiveKeyType](m_pkEmitterActiveKeys);
}
}   // namespace f4m_141c6ff40
