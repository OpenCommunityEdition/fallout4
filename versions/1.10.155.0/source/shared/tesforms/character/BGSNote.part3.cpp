#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1429d3e90
// `dynamic initializer for 'FutureRetroHolotapes_DO''   bgsnote.cpp:59
namespace f4m_1429d3ea0 {
extern unsigned char FutureRetroHolotapes_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FutureRetroHolotapes_DO();

void init_FutureRetroHolotapes_DO()
{
    BGSDefaultObject_ctor(FutureRetroHolotapes_DO_f, "FutureRetroHolotapes_DO", 0x5e, "A list of holotapes that satisfy the future retro achievement.");
    atexit_f(destroy_FutureRetroHolotapes_DO);
}
}   // namespace f4m_1429d3ea0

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

// @f4 0x142b6d540
// `dynamic atexit destructor for 'FutureRetroHolotapes_DO''
namespace f4m_142b6d550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FutureRetroHolotapes_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FutureRetroHolotapes_DO() { BGSDefaultObject_dtor(&FutureRetroHolotapes_DO_f); }
}   // namespace f4m_142b6d550
