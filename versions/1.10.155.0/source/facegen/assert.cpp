#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"

void fr2Assert(const char *fname, int line) {
    BSWARNING(WARN_DEFAULT, "FR2 ASSERT violation in %s line %i. Code may crash.", fname, line);
}

void fr2Error(const char *fname, int line, const char *msg) {
    BSWARNING(WARN_DEFAULT, "FR2 ERROR in %s line %i : '%s'. Code may crash.", fname, line, msg);
}
