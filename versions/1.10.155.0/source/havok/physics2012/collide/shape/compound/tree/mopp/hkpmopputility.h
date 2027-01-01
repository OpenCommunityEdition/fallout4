#pragma once

class hkpMoppCode;
class hkpMoppCompilerInput;
class hkpMoppMediator;
class hkpShapeContainer;
struct hkContainerHeapAllocator;
struct hkpMoppCodeReindexedTerminal;
template <class T, class U> class hkArray;

class hkpMoppUtility {
public:
    static hkpMoppCode *buildCode(const hkpShapeContainer *, const hkpMoppCompilerInput &, hkArray<hkpMoppCodeReindexedTerminal, hkContainerHeapAllocator> *);
protected:
    static hkpMoppCode *buildCodeInternal(hkpMoppMediator &, const hkpShapeContainer *, const hkpMoppCompilerInput &, hkArray<hkpMoppCodeReindexedTerminal, hkContainerHeapAllocator> *);
};
