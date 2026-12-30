/**
 * @brief Base class of all UI elements.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_CommandBuffer.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/ui2d/ui2d_Types.h>
#include <nn/util/util_IntrusiveList.h>
#include <nn/util/util_MathTypes.h>

namespace nn::ui2d {

class AnimTransform;
struct BuildArgSet;
class DrawInfo;
class Layout;
class Material;
class ResExtUserData;
struct ResExtUserDataList;
struct ResPane;

namespace detail {

class PaneBase {
public:
    PaneBase();
    virtual ~PaneBase();

    util::IntrusiveListNode m_Link;
};

}  // namespace detail

class Pane : public detail::PaneBase {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    struct CalculateContext;

    using PaneList = util::IntrusiveList<
        Pane,
        util::IntrusiveListMemberNodeTraits<detail::PaneBase, &detail::PaneBase::m_Link, Pane>>;

    enum HorizontalPosition {
        HorizontalPosition_Center = 0,
        HorizontalPosition_Left = 1,
        HorizontalPosition_Right = 2,
    };

    enum VerticalPosition {
        VerticalPosition_Center = 0,
        VerticalPosition_Top = 1,
        VerticalPosition_Bottom = 2,
    };

    Pane();
    Pane(const ResPane* block, const BuildArgSet& arg);
    Pane(const Pane& other);
    ~Pane() override;

    virtual void Finalize(gfx::Device* device);
    virtual util::Unorm8x4 GetVertexColor(s32 idx) const;
    virtual void SetVertexColor(s32 idx, const util::Unorm8x4& value);
    virtual u8 GetColorElement(s32 idx) const;
    virtual void SetColorElement(s32 idx, u8 value);
    virtual u8 GetVertexColorElement(s32 idx) const;
    virtual void SetVertexColorElement(s32 idx, u8 value);
    virtual u8 GetMaterialCount() const;
    virtual Material* GetMaterial(s32 idx) const;
    virtual Pane* FindPaneByName(const char* name, bool recursive);
    virtual const Pane* FindPaneByName(const char* name, bool recursive) const;
    virtual Material* FindMaterialByName(const char* name, bool recursive);
    virtual const Material* FindMaterialByName(const char* name, bool recursive) const;
    virtual void BindAnimation(AnimTransform* anim, bool recursive, bool enabled);
    virtual void UnbindAnimation(AnimTransform* anim, bool recursive);
    virtual void UnbindAnimationSelf(AnimTransform* anim);
    virtual void Calculate(DrawInfo& draw_info, CalculateContext& context, bool force_dirty);
    virtual void Draw(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer);
    virtual void DrawSelf(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer);

    const ResExtUserData* FindExtUserDataByName(const char* name) const;

    Pane* GetParent() { return m_Parent; }
    const Pane* GetParent() const { return m_Parent; }
    PaneList& GetChildList() { return m_ChildList; }
    const PaneList& GetChildList() const { return m_ChildList; }

    const util::Float3& GetTranslate() const { return m_Translate; }
    void SetTranslate(const util::Float3& translate) {
        m_Translate = translate;
        SetGlobalMatrixDirty();
    }
    void SetTranslate(f32 x, f32 y, f32 z) {
        m_Translate.x = x;
        m_Translate.y = y;
        m_Translate.z = z;
        SetGlobalMatrixDirty();
    }
    void SetTranslate(f32 x, f32 y) {
        m_Translate.x = x;
        m_Translate.y = y;
        SetGlobalMatrixDirty();
    }

    const Size& GetSize() const { return m_Size; }
    HorizontalPosition GetBasePositionX() const { return HorizontalPosition(m_BasePosition & 3); }
    VerticalPosition GetBasePositionY() const {
        return VerticalPosition((m_BasePosition >> 2) & 3);
    }

    bool IsVisible() const { return m_Flags & 1; }
    void SetVisible(bool visible) { m_Flags = (m_Flags & ~1) | u8(visible); }
    void SetGlobalMatrixDirty() { m_Flags |= 0x10; }

    const util::MatrixT4x3fType& GetGlobalMatrix() const { return m_GlobalMatrix; }
    const char* GetName() const { return m_Name; }

protected:
    virtual void LoadMtx(DrawInfo& draw_info);
    virtual Pane* FindPaneByNameRecursive(const char* name);
    virtual const Pane* FindPaneByNameRecursive(const char* name) const;
    virtual Material* FindMaterialByNameRecursive(const char* name);
    virtual const Material* FindMaterialByNameRecursive(const char* name) const;

private:
    /* 0x18 */ Pane* m_Parent;
    /* 0x20 */ PaneList m_ChildList;
    /* 0x30 */ util::Float3 m_Translate;
    /* 0x3c */ util::Float3 m_Rotate;
    /* 0x48 */ util::Float2 m_Scale;
    /* 0x50 */ Size m_Size;
    /* 0x58 */ u8 m_Flags;
    /* 0x59 */ u8 m_Alpha;
    /* 0x5a */ u8 m_GlobalAlpha;
    /* 0x5b */ u8 m_BasePosition;
    /* 0x5c */ u8 m_FlagsEx;
    /* 0x60 */ u32 m_SystemDataFlags;
    /* 0x68 */ const Layout* m_Layout;
    /* 0x70 */ util::MatrixT4x3fType m_GlobalMatrix;
    /* 0xa0 */ const util::MatrixT4x3fType* m_UserMatrix;
    /* 0xa8 */ const ResExtUserDataList* m_ExtUserDataList;
    /* 0xb0 */ void* m_AnimExtUserData;
    /* 0xb8 */ char m_Name[25];
    /* 0xd1 */ char m_UserData[9];
};
static_assert(sizeof(Pane) == 0xe0);

}  // namespace nn::ui2d
