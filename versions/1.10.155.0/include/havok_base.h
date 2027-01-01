#pragma once
#include "hkPlanarPrelude.h"

extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long auiIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
