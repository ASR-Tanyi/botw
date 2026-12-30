#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

/// User data that is attached to a pane or to a control.
class ResExtUserData {
public:
    const char* GetString() const { return reinterpret_cast<const char*>(this) + m_DataOffset; }
    const s32* GetIntArray() const {
        return reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(this) + m_DataOffset);
    }
    const f32* GetFloatArray() const {
        return reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(this) + m_DataOffset);
    }
    u16 GetCount() const { return m_Count; }

private:
    u32 m_NameOffset;
    u32 m_DataOffset;
    u16 m_Count;
    u8 m_Type;
};

}  // namespace nn::ui2d
