/**
 * @file ui2d_Parts.h
 * @brief Pane that contains another layout.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_Types.h>
#include <nn/util/util_IntrusiveList.h>

namespace nn::ui2d {

struct ResParts;

class Parts : public Pane {
public:
    NN_RUNTIME_TYPEINFO(Pane)

    Parts(const ResParts* block, const ResParts* override_block, const BuildArgSet& arg);
    Parts(const Parts& other);
    ~Parts() override;

    Layout* GetLayout() const { return m_pLayout; }
    void SetLayout(Layout* layout) { m_pLayout = layout; }

    /* 0xe0 */ util::IntrusiveListNode m_PartsLink;

protected:
    Pane* FindPaneByNameRecursive(const char* name) override;
    const Pane* FindPaneByNameRecursive(const char* name) const override;
    Material* FindMaterialByNameRecursive(const char* name) override;
    const Material* FindMaterialByNameRecursive(const char* name) const override;

private:
    /* 0xf0 */ Layout* m_pLayout;
    /* 0xf8 */ const ResParts* m_pResource;
};
static_assert(sizeof(Parts) == 0x100);

}  // namespace nn::ui2d
