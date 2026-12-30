#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

/// User data that is attached to a pane or to a control.
class ResExtUserData {
public:
    enum Type {
        Type_String = 0,
        Type_Int = 1,
        Type_Float = 2,
    };

    const char* GetName() const {
        return m_NameOffset != 0 ? reinterpret_cast<const char*>(this) + m_NameOffset : nullptr;
    }
    const char* GetString() const { return reinterpret_cast<const char*>(this) + m_DataOffset; }
    const s32* GetIntArray() const {
        return reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(this) + m_DataOffset);
    }
    const f32* GetFloatArray() const {
        return reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(this) + m_DataOffset);
    }
    u16 GetCount() const { return m_Count; }
    u8 GetType() const { return m_Type; }

private:
    u32 m_NameOffset;
    u32 m_DataOffset;
    u16 m_Count;
    u8 m_Type;
};

struct ResExtUserDataList {
    const ResExtUserData* GetArray() const {
        return reinterpret_cast<const ResExtUserData*>(this + 1);
    }
    u16 GetCount() const { return m_Count; }

    /* 0x00 */ u32 m_Signature;
    /* 0x04 */ u32 m_BlockSize;
    /* 0x08 */ u16 m_Count;
};

}  // namespace nn::ui2d
