#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x14010bd60
// BSSystemUtility::QUserDisengaged   bssystemutility.h:89
namespace f4m_14010bd70 {
struct Object;

struct Object
{
	char pad00[0xe4];
	unsigned char ue4;
};

unsigned char BSSystemUtility_GetUserSignedIn();

unsigned char BSSystemUtility_QUserDisengaged(Object* apThis)
{
	if (apThis->ue4)
	{
	unsigned char r0 = BSSystemUtility_GetUserSignedIn();
	unsigned __int64 v0 = r0;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14010bd70
