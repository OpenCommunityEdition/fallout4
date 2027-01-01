#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bstpathingfactory.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace BSPathingStream {

// A navmesh info goes by its ID, and the map finds it again.
template <>
struct Trait<BSNavmeshInfo *> {
    static bool Write(BSPathingStreamWrite &arStream, const BSNavmeshInfo *apVal) {
        unsigned int infoID = 0;
        if (apVal)
            infoID = apVal->GetNavMeshID();
        return arStream.WriteNumericID(infoID);
    }

    static bool Read(BSPathingStreamRead &arStream, BSNavmeshInfo *&arpVal) {
        unsigned int infoID = 0;
        bool bRet = arStream.ReadNumericID(infoID);
        if (infoID)
            arpVal = BSNavmeshInfoMap::QInstance().GetNavmeshInfo(infoID);
        else
            arpVal = nullptr;
        return bRet;
    }

    static BSNavmeshInfo *GetDefault() { return nullptr; }
};

template <>
struct Trait<const BSNavmeshInfo *> {
    static bool Write(BSPathingStreamWrite &arStream, const BSNavmeshInfo *apVal) {
        unsigned int infoID = 0;
        if (apVal)
            infoID = apVal->GetNavMeshID();
        return arStream.WriteNumericID(infoID);
    }

    static bool Read(BSPathingStreamRead &arStream, const BSNavmeshInfo *&arpVal) {
        unsigned int infoID = 0;
        bool bRet = arStream.ReadNumericID(infoID);
        if (infoID)
            arpVal = BSNavmeshInfoMap::QInstance().GetNavmeshInfo(infoID);
        else
            arpVal = nullptr;
        return bRet;
    }

    static const BSNavmeshInfo *GetDefault() { return nullptr; }
};

template <>
struct Trait<BSNavmeshTriHandle> {
    static bool Write(BSPathingStreamWrite &arStream, const BSNavmeshTriHandle &arVal) {
        arStream.Write(arVal.pNavMeshInfo);
        arStream.Write(arVal.usTriangle);
        return true;
    }

    static bool Read(BSPathingStreamRead &arStream, BSNavmeshTriHandle &arVal) {
        arStream.Read(arVal.pNavMeshInfo);
        arStream.Read(arVal.usTriangle);
        return true;
    }
};

template <>
struct Trait<NiPoint3>;

template <>
struct Trait<BSNavmeshTriLocation> {
    static bool Write(BSPathingStreamWrite &arStream, const BSNavmeshTriLocation &arVal);
    static bool Read(BSPathingStreamRead &arStream, BSNavmeshTriLocation &arVal);
};

template <>
struct Trait<BSNavmeshEdgeHandle> {
    static bool Write(BSPathingStreamWrite &arStream, const BSNavmeshEdgeHandle &arVal) {
        arStream.Write<BSNavmeshTriHandle>(arVal);
        arStream.Write(arVal.iEdgeIndex);
        return true;
    }

    static bool Read(BSPathingStreamRead &arStream, BSNavmeshEdgeHandle &arVal) {
        arStream.Read<BSNavmeshTriHandle>(arVal);
        arStream.Read(arVal.iEdgeIndex);
        return true;
    }
};

template <>
struct Trait<BSTSmartPointer<BSPathingDoor> > {
    typedef BSTPathingFactoryManager<BSPathingDoor, BSTSmartPointerIntrusiveRefCount, 64> FactoryManager;

    static bool Write(BSPathingStreamWrite &arStream, const BSTSmartPointer<BSPathingDoor> &arspVal) {
        return FactoryManager::Write(arStream, arspVal);
    }

    static bool Read(BSPathingStreamRead &arStream, BSTSmartPointer<BSPathingDoor> &arspVal) {
        return FactoryManager::Read(arStream, arspVal);
    }
};

template <class T, class Allocator>
struct Trait<BSTArray<T, Allocator> > {
    static bool Write(BSPathingStreamWrite &arStream, const BSTArray<T, Allocator> &arVal) {
        unsigned int iSize = arVal.QSize();
        arStream.Write(iSize);
        for (unsigned int i = 0; i < iSize; i++)
            Trait<T>::Write(arStream, arVal[i]);
        return true;
    }

    static bool Read(BSPathingStreamRead &arStream, BSTArray<T, Allocator> &arRetVal) {
        unsigned int iSize;
        arStream.Read(iSize);
        arRetVal.SetSize(iSize);
        for (unsigned int i = 0; i < iSize; i++)
            Trait<T>::Read(arStream, arRetVal[i]);
        return true;
    }
};

// An array that may be missing: then an empty one is written. One with an unknown mesh is not read.
template <>
struct Trait<BSTArray<const BSNavmeshInfo *> *> {
    static bool Write(BSPathingStreamWrite &arStream, const BSTArray<const BSNavmeshInfo *> *const &arpVal) {
        bool bWritten = arpVal != nullptr;
        if (bWritten)
            arStream.Write(*arpVal);
        else
            arStream.Write(BSTArray<const BSNavmeshInfo *>());
        return bWritten;
    }

    static bool Read(BSPathingStreamRead &arStream, BSTArray<const BSNavmeshInfo *> *&arpVal) {
        arpVal = new BSTArray<const BSNavmeshInfo *>();
        Trait<BSTArray<const BSNavmeshInfo *> >::Read(arStream, *arpVal);
        if (arpVal->QEmpty()) {
            delete arpVal;
            arpVal = nullptr;
        } else {
            bool bValid = true;
            for (unsigned int i = 0; bValid && i < arpVal->QSize(); ++i)
                bValid = (*arpVal)[i] != nullptr;
            if (!bValid) {
                delete arpVal;
                arpVal = nullptr;
            }
        }
        return true;
    }
};

template <class T, int uiSize>
struct Trait<BSTSmallArray<T, uiSize> > {
    typedef BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * uiSize> > ArrayType;

    static bool Write(BSPathingStreamWrite &arStream, const BSTSmallArray<T, uiSize> &arVal) {
        return Trait<ArrayType>::Write(arStream, arVal);
    }

    static bool Read(BSPathingStreamRead &arStream, BSTSmallArray<T, uiSize> &arRetVal) {
        return Trait<ArrayType>::Read(arStream, arRetVal);
    }
};

template <class Key, class Value, template <class, class> class ScatterTable>
struct Trait<BSTHashMap<Key, Value, ScatterTable> > {
    typedef BSTHashMap<Key, Value, ScatterTable> MapType;

    static bool Write(BSPathingStreamWrite &arStream, const MapType &arVal) {
        unsigned int iSize = arVal.QSize();
        arStream.Write(iSize);
        for (typename MapType::ConstIterator it = arVal.Begin(); it != arVal.End(); ++it) {
            Key key = Trait<Key>::GetDefault();
            Value val = Trait<Value>::GetDefault();
            arVal.GetAt(it, key, val);
            Trait<Key>::Write(arStream, key);
            Trait<Value>::Write(arStream, val);
        }
        return true;
    }

    static bool Read(BSPathingStreamRead &arStream, MapType &arRetVal) {
        arRetVal.Clear();
        unsigned int iSize;
        arStream.Read(iSize);
        for (unsigned int i = 0; i < iSize; i++) {
            Key key;
            Trait<Key>::Read(arStream, key);
            Value val;
            Trait<Value>::Read(arStream, val);
            arRetVal.SetAt(key, val);
        }
        return true;
    }
};

template <>
struct Trait<NiPoint3> {
    static bool Write(BSPathingStreamWrite &arStream, const NiPoint3 &arVal) {
        arStream.Write(arVal.x);
        arStream.Write(arVal.y);
        arStream.Write(arVal.z);
        return true;
    }

    static bool Read(BSPathingStreamRead &arStream, NiPoint3 &arVal) {
        arStream.Read(arVal.x);
        arStream.Read(arVal.y);
        arStream.Read(arVal.z);
        return true;
    }
};

template <>
struct Trait<NiPoint3A> {
    static bool Write(BSPathingStreamWrite &arStream, const NiPoint3A &arVal) {
        arStream.Write(arVal.x);
        arStream.Write(arVal.y);
        arStream.Write(arVal.z);
        return true;
    }

    static bool Read(BSPathingStreamRead &arStream, NiPoint3A &arVal) {
        arStream.Read(arVal.x);
        arStream.Read(arVal.y);
        arStream.Read(arVal.z);
        return true;
    }
};

inline bool Trait<BSNavmeshTriLocation>::Write(BSPathingStreamWrite &arStream, const BSNavmeshTriLocation &arVal) {
    arStream.Write<BSNavmeshTriHandle>(arVal);
    arStream.Write(arVal.Location);
    return true;
}

inline bool Trait<BSNavmeshTriLocation>::Read(BSPathingStreamRead &arStream, BSNavmeshTriLocation &arVal) {
    arStream.Read<BSNavmeshTriHandle>(arVal);
    arStream.Read(arVal.Location);
    return true;
}

}  // namespace BSPathingStream
