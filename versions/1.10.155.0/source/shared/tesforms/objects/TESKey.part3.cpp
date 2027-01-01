#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1429c3df0
// `anonymous namespace'::`dynamic initializer for 'sKeyFactory''   teskey.cpp:17
namespace f4m_1429c3e00 {
extern void* sKeyFactory_f;
extern void* DAT_142c78048[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sKeyFactory();
int atexit_f(void (*apFunc)());

void init_sKeyFactory()
{
	IFormFactory_RegisterFormFactory(0x2f, &sKeyFactory_f);
	sKeyFactory_f = DAT_142c78048;
	atexit_f(destroy_sKeyFactory);
}
}   // namespace f4m_1429c3e00
