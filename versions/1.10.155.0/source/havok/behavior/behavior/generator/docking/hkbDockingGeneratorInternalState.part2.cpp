#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb420
// hkbDockingGenerator::createInternalState   hkbdockinggeneratorinternalstate.cpp:16
namespace f4m_141fcb430 {
// src: PC_PDB_2019 0x141fcb430 hkbDockingGeneratorInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbDockingGeneratorInternalState {
public:
  virtual ~hkbDockingGeneratorInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbDockingGeneratorInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbDockingGeneratorInternalState* hkbDockingGenerator_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x20);
  hkbDockingGeneratorInternalState* r = 0;
  if (p) r = new (p) hkbDockingGeneratorInternalState();
  return r;
}
}   // namespace f4m_141fcb430

// @f4 0x141fcb470
// hkbDockingGenerator::getInternalState   hkbdockinggeneratorinternalstate.cpp:21
namespace f4m_141fcb480 {
void hkbDockingGenerator_getInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 200);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0xcc);
  *(uint32_t *)(argument2 + 0x18) = *(uint32_t *)(argument1 + 0xd0);
  *(uint32_t *)(argument2 + 0x1c) = *(uint32_t *)(argument1 + 0xd4);
  return;
}
}   // namespace f4m_141fcb480

// @f4 0x141fcb4a0
// hkbDockingGenerator::setInternalState   hkbdockinggeneratorinternalstate.cpp:31
namespace f4m_141fcb4b0 {
void hkbDockingGenerator_setInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 200) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0xcc) = *(uint32_t *)(argument2 + 0x14);
  *(uint32_t *)(argument1 + 0xd0) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)(argument1 + 0xd4) = *(uint32_t *)(argument2 + 0x1c);
  return;
}
}   // namespace f4m_141fcb4b0
