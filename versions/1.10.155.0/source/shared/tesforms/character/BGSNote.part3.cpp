#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1429d3f50
// `anonymous namespace'::`dynamic initializer for 'sNoteFactory''   bgsnote.cpp:63
namespace f4m_1429d3f60 {
extern void* sNoteFactory_f;
extern void* DAT_142cb5f68[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sNoteFactory();
int atexit_f(void (*apFunc)());

void init_sNoteFactory()
{
	IFormFactory_RegisterFormFactory(0x32, &sNoteFactory_f);
	sNoteFactory_f = DAT_142cb5f68;
	atexit_f(destroy_sNoteFactory);
}
}   // namespace f4m_1429d3f60
