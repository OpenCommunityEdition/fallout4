#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1422734d0
// Scaleform::GFx::Button::Button   gfx_button.cpp:120
namespace f4m_1422734e0 {
// GFx::Button vftables (DisplayObject part, second part)
extern const void* const DAT_142edfa80[];
extern const void* const DAT_142edfe30[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    namespace Render
    {
        class TreeContainer;

        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class __declspec(align(16)) Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
            Rect(const Rect& r) { this->x1 = r.x1; this->y1 = r.y1; this->x2 = r.x2; this->y2 = r.y2; }
        };
    }

    namespace GFx
    {
        class ASMovieRootBase;
        class MovieDefImpl;
        class InteractiveObject;

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class Scale9Grid : public Render::Rect<float>
        {
        };

        // stand-in: only the fields reached here
        class ButtonDef
        {
        public:
            Scale9Grid* GetScale9Grid() const { return pScale9Grid; }

            void* unk00[10];
            Scale9Grid* pScale9Grid;
            bool Menu;
        };

        // stand-in: the vftable at 0x18 is stored by hand
        class InteractiveObject
        {
        public:
            enum
            {
                Flag_TrackAsMenu = 0x4000
            };

            InteractiveObject(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);
            virtual void vf00();

            void SetTrackAsMenuFlag(bool v)
            {
                if (v)
                    Flags |= Flag_TrackAsMenu;
                else
                    Flags &= ~Flag_TrackAsMenu;
            }

            void* unk08[2];
            const void* const* vfptr18;
            void* unk20[19];
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void* pDisplayCallback;
            void* DisplayCallbackUserPtr;
        };

        // The game's Button vftables (DAT_142edfa80 / DAT_142edfe30) have no symbol-map names,
        // so the ctor stores them by hand.
        class __declspec(novtable) Button : public InteractiveObject
        {
        public:
            struct CharToRec;
            struct StateCharacters
            {
                Ptr<Render::TreeContainer> pRenNode;
                ArrayLH<CharToRec> Characters;
            };

            Button(ButtonDef* def, MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* parent, ResourceId id);

            virtual void SetScale9Grid(const Render::Rect<float>& gr);

            ButtonDef* pDef;
            StateCharacters States[4];
            int LastMouseFlags;
            int mMouseFlags;
            int MouseState;
        };

        // src: PC_PDB_2019 0x1422734e0
        Button::Button(ButtonDef* def, MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* parent, ResourceId id)
            : InteractiveObject(pbindingDefImpl, pasRoot, parent, id), pDef((*reinterpret_cast<const void* const**>(this) = DAT_142edfa80, vfptr18 = DAT_142edfe30, def))
        {
            LastMouseFlags = 0;
            mMouseFlags = 0;
            MouseState = 0;
            Render::Rect<float> r = def->GetScale9Grid() ? *def->GetScale9Grid() : Render::Rect<float>();
            SetScale9Grid(r);
            SetTrackAsMenuFlag(pDef->Menu);
        }
    }
}
}   // namespace f4m_1422734e0

// @f4 0x142273bc0
// Scaleform::GFx::Button::GetBoundsOfRecord   gfx_button.cpp:369
namespace f4m_142273bd0 {
// src: PC_PDB_2019 0x142273bd0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructors, SetRect, assignment)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            explicit Rect(T value) { SetRect(value, value); }
            Rect(const Rect& other) { SetRect(other); }

            void SetRect(T sizeX, T sizeY) { SetRect(0, 0, sizeX, sizeY); }
            void SetRect(T newX1, T newY1, T newX2, T newY2)
            {
                this->x1 = newX1;
                this->y1 = newY1;
                this->x2 = newX2;
                this->y2 = newY2;
            }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, SetMatrix, Prepend, operators)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1.0f;
                this->M[0][1] = 0.0f;
                this->M[0][2] = 0.0f;
                this->M[0][3] = 0.0f;
                this->M[1][0] = 0.0f;
                this->M[1][1] = 1.0f;
                this->M[1][2] = 0.0f;
                this->M[1][3] = 0.0f;
            }

            void SetMatrix(const Matrix2x4& other)
            {
                this->M[0][0] = other.M[0][0];
                this->M[0][1] = other.M[0][1];
                this->M[0][2] = other.M[0][2];
                this->M[0][3] = other.M[0][3];
                this->M[1][0] = other.M[1][0];
                this->M[1][1] = other.M[1][1];
                this->M[1][2] = other.M[1][2];
                this->M[1][3] = other.M[1][3];
            }

            // the other transform applies first, then this one
            Matrix2x4& Prepend(const Matrix2x4& other)
            {
                const Matrix2x4 old = *this;
                this->M[0][0] = old.M[0][0] * other.M[0][0] + old.M[0][1] * other.M[1][0];
                this->M[1][0] = old.M[1][0] * other.M[0][0] + old.M[1][1] * other.M[1][0];
                this->M[0][1] = old.M[0][0] * other.M[0][1] + old.M[0][1] * other.M[1][1];
                this->M[1][1] = old.M[1][0] * other.M[0][1] + old.M[1][1] * other.M[1][1];
                this->M[0][2] = this->M[1][2] = 0;
                this->M[0][3] = old.M[0][0] * other.M[0][3] + old.M[0][1] * other.M[1][3] + old.M[0][3];
                this->M[1][3] = old.M[1][0] * other.M[0][3] + old.M[1][1] * other.M[1][3] + old.M[1][3];
                return *this;
            }

            Matrix2x4(const Matrix2x4& other) { SetMatrix(other); }
            const Matrix2x4& operator=(const Matrix2x4& other)
            {
                SetMatrix(other);
                return *this;
            }
            const Matrix2x4& operator*=(const Matrix2x4& other) { return Prepend(other); }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots GetMatrix and GetBounds)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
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
            virtual Render::RectF GetBounds(const Render::Matrix2x4<float>& transform) const;
        };

        // src: PDB 1.10.155 (GetBoundsOfRecord)
        class Button
        {
        public:
            Render::RectF GetBoundsOfRecord(const Render::Matrix2x4<float>& transform, DisplayObjectBase* pch) const;
        };

        Render::RectF Button::GetBoundsOfRecord(const Render::Matrix2x4<float>& transform, DisplayObjectBase* pch) const
        {
            // without a character the record has empty bounds
            Render::RectF result(0);
            Render::Matrix2x4<float> m;

            if (pch)
            {
                // the record's bounds in the given space: the character's own matrix comes first
                m = transform;
                m *= pch->GetMatrix();
                result = pch->GetBounds(m);
            }

            return result;
        }
    }
}
}   // namespace f4m_142273bd0

// @f4 0x1422740e0
// Scaleform::GFx::Button::GetRectBounds   gfx_button.cpp:386
namespace f4m_1422740f0 {
// src: PC_PDB_2019 0x1422740f0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, operator=)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            explicit Rect(float value) { SetRect(value, value); }

            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(float width, float height) { SetRect(0, 0, width, height); }
            void SetRect(const Rect& rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }

            const Rect& operator=(const Rect& rect)
            {
                SetRect(rect);
                return *this;
            }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructors, SetIdentity, SetMatrix, Prepend, operator=, operator*=)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& matrix) { SetMatrix(matrix); }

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

            void SetMatrix(const Matrix2x4& matrix)
            {
                M[0][0] = matrix.M[0][0];
                M[0][1] = matrix.M[0][1];
                M[0][2] = matrix.M[0][2];
                M[0][3] = matrix.M[0][3];
                M[1][0] = matrix.M[1][0];
                M[1][1] = matrix.M[1][1];
                M[1][2] = matrix.M[1][2];
                M[1][3] = matrix.M[1][3];
            }

            Matrix2x4& Prepend(const Matrix2x4& matrix)
            {
                Matrix2x4 old = *this;
                M[0][0] = old.M[0][0] * matrix.M[0][0] + old.M[0][1] * matrix.M[1][0];
                M[1][0] = old.M[1][0] * matrix.M[0][0] + old.M[1][1] * matrix.M[1][0];
                M[0][1] = old.M[0][0] * matrix.M[0][1] + old.M[0][1] * matrix.M[1][1];
                M[1][1] = old.M[1][0] * matrix.M[0][1] + old.M[1][1] * matrix.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = old.M[0][0] * matrix.M[0][3] + old.M[0][1] * matrix.M[1][3] + old.M[0][3];
                M[1][3] = old.M[1][0] * matrix.M[0][3] + old.M[1][1] * matrix.M[1][3] + old.M[1][3];
                return *this;
            }

            const Matrix2x4& operator=(const Matrix2x4& matrix)
            {
                SetMatrix(matrix);
                return *this;
            }

            const Matrix2x4& operator*=(const Matrix2x4& matrix) { return Prepend(matrix); }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (slots)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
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
            virtual Render::Rect<float> GetRectBounds(const Render::Matrix2x4<float>& transform) const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (base, GetRectBounds)
        class Button : public InteractiveObject
        {
        public:
            Render::Rect<float> GetRectBounds(const Render::Matrix2x4<float>& transform, DisplayObjectBase* pch) const;
        };

        Render::Rect<float> Button::GetRectBounds(const Render::Matrix2x4<float>& transform, DisplayObjectBase* pch) const
        {
            // the bounds of one state character, in the given transform
            Render::Rect<float> bounds(0);
            Render::Matrix2x4<float> m;

            if (pch)
            {
                m = transform;
                m *= pch->GetMatrix();
                bounds = pch->GetRectBounds(m);
            }

            return bounds;
        }
    }
}
}   // namespace f4m_1422740f0

// @f4 0x142274f10
// Scaleform::GFx::Button::PropagateScale9GridExists   gfx_button.cpp:148
namespace f4m_142274f20 {
// src: PC_PDB_2019 0x142274f20 (function name, class names)
// src: PDB 1.10.155 (member and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (member, conversion)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T> class RectData;
        template <class T> class Rect;

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, IsEmpty)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
        };
    }

    namespace GFx
    {
        class InteractiveObject;
        class ButtonRecord;

        // src: PDB 1.10.155 (FlagMasks values, slots, member, scale9 grid and kind helpers)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_Scale9GridExists = 1,
                Mask_InteractiveObject = 0x80
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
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
            virtual void PropagateScale9GridExists();

            Render::Rect<float> GetScale9Grid() const;
            bool HasScale9Grid() const { return !GetScale9Grid().IsEmpty(); }

            bool DoesScale9GridExist() const { return (Flags & Mask_Scale9GridExists) != 0; }
            void SetScale9GridExists(bool exists)
            {
                if (exists)
                {
                    Flags |= Mask_Scale9GridExists;
                }
                else
                {
                    Flags &= ~Mask_Scale9GridExists;
                }
            }

            bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
            InteractiveObject* CharToInteractiveObject();

            uint8_t unknown008[0x62];
            unsigned short Flags;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown070[0x68];
        };

        inline InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
        {
            return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
        }

        // src: PDB 1.10.155 (base, StateCharacters, CharToRec, members, PropagateScale9GridExists)
        class Button : public InteractiveObject
        {
        public:
            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const ButtonRecord* Record;
            };

            struct StateCharacters
            {
                uint8_t unknown000[0x8];
                ArrayLH<CharToRec, 2, ArrayDefaultPolicy> Characters;
            };

            virtual void PropagateScale9GridExists();

            uint8_t unknown0d8[0x8];
            StateCharacters States[4];
        };

        void Button::PropagateScale9GridExists()
        {
            bool hasGrid = HasScale9Grid();
            // a grid of this button's own stops the clean-up
            if (!DoesScale9GridExist() && hasGrid)
            {
                return;
            }

            for (unsigned __int64 s = 0; s < 4; ++s)
            {
                ArrayLH<CharToRec, 2, ArrayDefaultPolicy>& characters = States[s].Characters;
                for (unsigned __int64 i = 0; i < characters.GetSize(); ++i)
                {
                    DisplayObjectBase* character = characters[i].Char;
                    if (!character)
                    {
                        continue;
                    }
                    InteractiveObject* interactive = character->CharToInteractiveObject();
                    if (interactive)
                    {
                        interactive->SetScale9GridExists(DoesScale9GridExist() || hasGrid);
                        interactive->PropagateScale9GridExists();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142274f20

// @f4 0x142275190
// Scaleform::GFx::Button::SetScale9Grid   gfx_button.cpp:139
namespace f4m_1422751a0 {
typedef void (*Callback1V)(uint64_t);
extern uint64_t security_cookie;
extern uint64_t GFx_DisplayObjectBase_GetScale9Grid(uint64_t, uint64_t);
extern void GFx_DisplayObjectBase_SetScale9Grid(uint64_t, uint64_t);

void GFx_Button_SetScale9Grid(int64_t *argument1,float *argument2)
{
  bool value1;
  float *value2;
  uint8_t buffer48 [32];
  uint8_t buffer28 [16];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer48;
  value2 = (float *)GFx_DisplayObjectBase_GetScale9Grid((uint64_t)(argument1), (uint64_t)(buffer28));
  if ((((*argument2 == *value2) && (argument2[2] == value2[2])) && (argument2[1] == value2[1])) &&
     (argument2[3] == value2[3])) {
    value1 = false;
  }
  else {
    value1 = true;
  }
  GFx_DisplayObjectBase_SetScale9Grid((uint64_t)(argument1), (uint64_t)(argument2));
  if ((argument2[2] <= *argument2) || (argument2[3] <= argument2[1])) {
    *(uint16_t *)((int64_t)argument1 + 0x6a) = *(uint16_t *)((int64_t)argument1 + 0x6a) & 0xfffe;
  }
  else {
    *(uint16_t *)((int64_t)argument1 + 0x6a) = *(uint16_t *)((int64_t)argument1 + 0x6a) | 1;
  }
  if (value1) {
    ((Callback1V)(*(uint64_t *)(*argument1 + 0xa0)))((uint64_t)(argument1));
  }
  return;
}
}   // namespace f4m_1422751a0
