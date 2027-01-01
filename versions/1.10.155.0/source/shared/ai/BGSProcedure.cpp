#include "bscore/bstarray.h"
#include "shared/ai/bgsprocedure.h"

unsigned int BGSProcedureBase::ParameterArray::QNumParams() const {
    return ParametersA.QSize();
}
