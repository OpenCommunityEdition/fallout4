#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x142405d20
// Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::inputModeGet   as3_obj_ui_multitouch.cpp:42
namespace f4m_142405d30 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        class MovieImpl
        {
        public:
            enum MultitouchInputMode
            {
                MTI_None = 0,
                MTI_TouchPoint = 1,
                MTI_Gesture = 2,
                MTI_Mixed = 3
            };

            MultitouchInputMode GetMultitouchInputMode() const;
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            // stand-in: the AS3 movie root keeps the movie at 0x10
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                void* unk00[2];
                MovieImpl* pMovieImpl;
            };

            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[87];
                MovieRoot* pMovieRoot;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };
            }

            class Class
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_ui
                {
                    class Multitouch : public Class
                    {
                    public:
                        void inputModeGet(ASString& result);
                    };

                    // src: PC_PDB_2019 0x142405d30
                    void Multitouch::inputModeGet(ASString& result)
                    {
                        VM& vm = GetVM();
                        switch (vm.GetMovieRoot()->GetMovieImpl()->GetMultitouchInputMode())
                        {
                        case MovieImpl::MTI_TouchPoint:
                            result = vm.GetStringManager().CreateConstString("touchPoint");
                            break;
                        case MovieImpl::MTI_Gesture:
                            result = vm.GetStringManager().CreateConstString("gesture");
                            break;
                        case MovieImpl::MTI_Mixed:
                            result = vm.GetStringManager().CreateConstString("mixed");
                            break;
                        default:
                            result = vm.GetStringManager().CreateConstString("none");
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142405d30

// @f4 0x142405ff0
// Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::supportedGesturesGet   as3_obj_ui_multitouch.cpp:87
namespace f4m_142406000 {
// src: PC_PDB_2019 0x142406000 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrlen)
    inline unsigned __int64 SFstrlen(const char* str)
    {
        return strlen(str);
    }

    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* object) : pV(object) {}

        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (GestureMask values)
        class MultitouchInterface
        {
        public:
            enum GestureMask
            {
                MTG_Pan = 1,
                MTG_Zoom = 2,
                MTG_Rotate = 4,
                MTG_Swipe = 8
            };
        };

        // src: PDB 1.10.155 (GetSupportedGesturesMask)
        class MovieImpl
        {
        public:
            unsigned long GetSupportedGesturesMask() const;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            uint8_t unknown018[0x10];
        };

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor, GetNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* str, unsigned __int64 length, unsigned long stringFlags);

            ASString CreateConstString(const char* str) { return ASString(CreateConstStringNode(str, SFstrlen(str), 0)); }
        };

        // src: PDB 1.10.155 (members, CreateConstString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* str) const { return pStringManager->CreateConstString(str); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class VM;

            // src: PDB 1.10.155 (member, GetVM, Alloc)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<AS3::Traits>
            {
            public:
                AS3::Traits& operator*() const { return *pObject; }

                AS3::Traits* pObject;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                AS3::Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<AS3::Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, GetStringManager, GetITraitsVectorString)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                InstanceTraits::Traits& GetITraitsVectorString() const;

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x2b8];
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieImpl* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); }

                MovieRoot* pMovieRoot;
            };

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String;
                }
            }

            namespace Instances
            {
                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, constructor, PushBack)
                    class Vector_String : public Object
                    {
                        friend class InstanceTraits::fl_vec::Vector_String;

                    public:
                        void PushBack(ASStringNode* node);

                    protected:
                        Vector_String(InstanceTraits::Traits& t);
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, MakeInstance)
                    class Vector_String : public InstanceTraits::Traits
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& traits)
                        {
                            return Pickable<Instances::fl_vec::Vector_String>(new (traits.Alloc()) Instances::fl_vec::Vector_String(traits));
                        }
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator->, operator=, Pick, Release)
            template <>
            class SPtr<Instances::fl_vec::Vector_String>
            {
            public:
                Instances::fl_vec::Vector_String* operator->() const { return pObject; }

                SPtr& operator=(Pickable<Instances::fl_vec::Vector_String> value) { return Pick(value); }

                SPtr& Pick(Pickable<Instances::fl_vec::Vector_String> value)
                {
                    if (value.GetPtr() != pObject)
                    {
                        Release();
                        pObject = value.GetPtr();
                    }
                    return *this;
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_vec::Vector_String*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Instances::fl_vec::Vector_String* pObject;
            };

            namespace Classes
            {
                namespace fl_ui
                {
                    // src: PDB 1.10.155 (base, supportedGesturesGet)
                    class Multitouch : public Class
                    {
                    public:
                        void supportedGesturesGet(SPtr<Instances::fl_vec::Vector_String>& result);
                    };

                    void Multitouch::supportedGesturesGet(SPtr<Instances::fl_vec::Vector_String>& result)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        unsigned long gestures = vm.GetMovieImpl()->GetSupportedGesturesMask();
                        InstanceTraits::fl_vec::Vector_String& traits = static_cast<InstanceTraits::fl_vec::Vector_String&>(vm.GetITraitsVectorString());

                        // one name per gesture the movie supports
                        result = traits.MakeInstance(traits);
                        if (gestures & MultitouchInterface::MTG_Pan)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("pan").GetNode());
                        }
                        if (gestures & MultitouchInterface::MTG_Rotate)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("rotate").GetNode());
                        }
                        if (gestures & MultitouchInterface::MTG_Swipe)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("swipe").GetNode());
                        }
                        if (gestures & MultitouchInterface::MTG_Zoom)
                        {
                            result->PushBack(vm.GetStringManager().CreateConstString("zoom").GetNode());
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142406000
