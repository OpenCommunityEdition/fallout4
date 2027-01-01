// @f4 0x14267da00
// ??$_Eval@Vrandom_device@std@@@?$uniform_real@N@std@@AEBANAEAVrandom_device@1@AEBUparam_type@01@@Z
#include "f4_common.h"
#include <random>
// std::uniform_real<double>::_Eval<std::random_device>  // src: modding community (Buffout 4 PDB)
template double std::uniform_real<double>::_Eval<std::random_device>(std::random_device&, const std::uniform_real<double>::param_type&) const;
