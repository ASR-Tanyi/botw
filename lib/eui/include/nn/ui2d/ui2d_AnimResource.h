#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

struct ResAnimationBlock;
struct ResAnimationShareBlock;
struct ResAnimationTagBlock;

/// Provides access to an animation resource file.
class AnimResource {
public:
    AnimResource() = default;
    explicit AnimResource(const void* resource) { Set(resource); }

    void Set(const void* resource);

    const ResAnimationBlock* GetResourceBlock() const { return m_pResBlock; }
    const char* GetTagName() const;
    u16 GetGroupCount() const;
    bool IsDescendingBind() const;

private:
    const void* m_pFileHeader = nullptr;
    const ResAnimationBlock* m_pResBlock = nullptr;
    const ResAnimationTagBlock* m_pTagBlock = nullptr;
    const ResAnimationShareBlock* m_pShareBlock = nullptr;
};

}  // namespace nn::ui2d
