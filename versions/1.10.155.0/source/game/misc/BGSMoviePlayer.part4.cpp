#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>

// @f4 0x140d1d590
// BGSMoviePlayer::GetScreenWidth   bgsmovieplayer.cpp:93
namespace f4m_140d1d5a0 {
// mov eax, dword ptr [rip -> DAT_146541f68]. // src: reasoned name

extern "C" { extern int DAT_146541f68; }

int BGSMoviePlayer_GetScreenWidth(void)
{
    return DAT_146541f68;
}
}   // namespace f4m_140d1d5a0

// @f4 0x140d1d5a0
// BGSMoviePlayer::GetScreenHeight   bgsmovieplayer.cpp:99
namespace f4m_140d1d5b0 {
// mov eax, dword ptr [rip -> DAT_146541f6c]. // src: reasoned name

extern "C" { extern int DAT_146541f6c; }

int BGSMoviePlayer_GetScreenHeight(void)
{
    return DAT_146541f6c;
}
}   // namespace f4m_140d1d5b0

// @f4 0x140d1d5b0
// BGSMoviePlayer::IsRendererInsideFrame   bgsmovieplayer.cpp:105
namespace f4m_140d1d5c0 {
extern uint8_t DAT_146541f90;

uint32_t BGSMoviePlayer_IsRendererInsideFrame()
{
    return DAT_146541f90;
}
}   // namespace f4m_140d1d5c0
