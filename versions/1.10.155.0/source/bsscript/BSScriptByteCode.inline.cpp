// The inline functions and templates of headers that the original's compiler wrote out for BSScriptByteCode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { namespace ByteCode { class __declspec(dllexport) Argument; } }
class __declspec(dllexport) BSBitReader;

#include "bscore/bscoreutils.h"
#include "bsmain/bsbitstream.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptconstants.h"

template void BSSwap<BSScript::ByteCode::Argument::Type>(BSScript::ByteCode::Argument::Type &, BSScript::ByteCode::Argument::Type &);
template BSScript::ByteCode::Argument::Type && std::move<BSScript::ByteCode::Argument::Type &>(BSScript::ByteCode::Argument::Type &);
