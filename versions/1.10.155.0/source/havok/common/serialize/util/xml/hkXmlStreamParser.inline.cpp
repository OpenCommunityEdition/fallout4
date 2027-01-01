// The inline functions and templates of headers that the original's compiler wrote out for hkXmlStreamParser.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkXmlStreamParser;
struct __declspec(dllexport) hkSubString;
class __declspec(dllexport) hkXmlLexAnalyzer;
class __declspec(dllexport) hkParserBuffer;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/substring/hksubstring.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/util/xml/hkparserbuffer.h"
#include "havok/common/serialize/util/xml/hkxmllexanalyzer.h"
#include "havok/common/serialize/util/xml/hkxmlstreamparser.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::construct<hkXmlStreamParser::SubString>(hkXmlStreamParser::SubString *, int, hkTrait::TraitBool<0>);
template hkArray<hkXmlStreamParser::SubString, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkXmlStreamParser::SubString>::hkArrayBase();
template hkXmlStreamParser::SubString & hkArrayBase<hkXmlStreamParser::SubString>::operator[](int);
template hkXmlStreamParser::SubString const & hkArrayBase<hkXmlStreamParser::SubString>::operator[](int) const;
template hkXmlStreamParser::SubString & hkArrayBase<hkXmlStreamParser::SubString>::_expandOne(hkMemoryAllocator &);
template hkXmlStreamParser::SubString & hkArray<hkXmlStreamParser::SubString, hkContainerHeapAllocator>::expandOne();
template struct Emit<const hkArray<const char *, hkContainerHeapAllocator> & (hkXmlStreamParser::*)() const, &hkXmlStreamParser::getKeys>;
template int hkArrayBase<hkXmlStreamParser::SubString>::getSize() const;
