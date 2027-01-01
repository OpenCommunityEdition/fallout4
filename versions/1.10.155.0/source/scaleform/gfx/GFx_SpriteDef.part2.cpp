#include "f4_common.h"
#include <limits.h>
#include <intrin.h>

// @f4 0x142315bb0
// Scaleform::GFx::PlaceObjectTag::Execute   gfx_spritedef.cpp:594
namespace f4m_142315bc0 {
// src: PC_PDB_2019 0x142315bc0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    class ArrayDefaultPolicy;
    template <class T, int Id, class Policy> class ArrayLH;

    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (member, constructor, destructor)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum value)
        enum BlendMode
        {
            Blend_None = 0
        };

        // src: PDB 1.10.155 (member, constructor)
        class Cxform
        {
        public:
            Cxform();

            float M[2][4];
        };

        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }
        };

        // src: PDB 1.10.155 (base)
        class FilterSet : public RefCountImpl
        {
        };
    }

    namespace GFx
    {
        class SwfEvent;
        struct CharacterCreateInfo;
        class Sprite;
        class DisplayObjContainer;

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
            uint8_t unknown01c[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode, CreateEmptyString)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASString CreateEmptyString() { return ASString(GetEmptyStringNode()); }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (member, constructor, InvalidId)
        class ResourceId
        {
        public:
            enum IdTypeConstants
            {
                InvalidId = 0x40000
            };

            ResourceId() : Id(InvalidId) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (member, constructor)
        struct CharPosInfoFlags
        {
            CharPosInfoFlags() : Flags(0) {}

            unsigned short Flags;
        };

        // src: PDB 1.10.155 (members, constructor)
        class CharPosInfo
        {
        public:
            CharPosInfo()
            {
                Ratio = 0.0f;
                Depth = 0;
                ClipDepth = 0;
                BlendMode = Render::Blend_None;
                ClassName = 0;
                Visible = 1;
            }

            Render::Cxform ColorTransform;
            Render::Matrix2x4<float> Matrix_1;
            Ptr<Render::FilterSet> pFilters;
            float Ratio;
            int Depth;
            ResourceId CharacterId;
            const char* ClassName;
            unsigned short ClipDepth;
            CharPosInfoFlags Flags;
            unsigned char BlendMode;
            unsigned char Visible;
        };

        // src: PDB 1.10.155 (slots, CharToSprite_Unsafe)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();

            Sprite* CharToSprite_Unsafe();
        };

        // src: PDB 1.10.155 (base, slots)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
        };

        // src: PDB 1.10.155 (base, slots, GetStringManager)
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void unknown328();
            virtual void unknown330();
            virtual void unknown338();
            virtual void unknown340();
            virtual void unknown348();
            virtual void unknown350();
            virtual void unknown358();
            virtual void unknown360();
            virtual void unknown368();
            virtual void unknown370();
            virtual void unknown378();
            virtual void unknown380();
            virtual void unknown388();
            virtual void unknown390();
            virtual void unknown398();
            virtual void unknown3a0();
            virtual void unknown3a8();

            ASStringManager* GetStringManager() const;
        };

        // src: PDB 1.10.155 (base, slot 118)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual DisplayObjectBase* AddDisplayObject(const CharPosInfo& pos, const ASString& name,
                                                        const ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy>* eventHandlers,
                                                        const void* initSource, unsigned int createFrame = UINT_MAX,
                                                        unsigned long addFlags = 0, CharacterCreateInfo* pcharCreateOverride = 0,
                                                        InteractiveObject* origChar = 0);
        };

        // src: PDB 1.10.155 (base, AddDisplayObject)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual DisplayObjectBase* AddDisplayObject(const CharPosInfo& pos, const ASString& name,
                                                        const ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy>* eventHandlers,
                                                        const void* initSource, unsigned int createFrame = UINT_MAX,
                                                        unsigned long addFlags = 0, CharacterCreateInfo* pcharCreateOverride = 0,
                                                        InteractiveObject* origChar = 0);
        };

        // the caller has checked that this is a sprite
        inline Sprite* DisplayObjectBase::CharToSprite_Unsafe()
        {
            return static_cast<Sprite*>(this);
        }

        // src: PDB 1.10.155 (slots, Execute)
        class ExecuteTag
        {
        public:
            virtual ~ExecuteTag();
            virtual void Execute(DisplayObjContainer* m);
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
        };

        // src: PDB 1.10.155 (base, UnpackedData, Unpack)
        class GFxPlaceObjectBase : public ExecuteTag
        {
        public:
            struct UnpackedData
            {
                CharPosInfo Pos;
                uint8_t unknown070[0x20];
            };

            virtual void Unpack(UnpackedData& data) = 0;
        };

        // src: PDB 1.10.155 (base, Execute, Unpack)
        class PlaceObjectTag : public GFxPlaceObjectBase
        {
        public:
            virtual void Execute(DisplayObjContainer* m);
            virtual void Unpack(UnpackedData& data);
        };

        void PlaceObjectTag::Execute(DisplayObjContainer* m)
        {
            UnpackedData data;
            Unpack(data);
            ASStringManager* stringManager = m->GetStringManager();
            // 4: the display list's place-object flag
            m->CharToSprite_Unsafe()->AddDisplayObject(data.Pos, stringManager->CreateEmptyString(), 0, 0, UINT_MAX, 4);
        }
    }
}
}   // namespace f4m_142315bc0

