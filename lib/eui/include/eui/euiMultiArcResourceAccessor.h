#pragma once

#include <nn/ui2d/ui2d_ArcExtractor.h>
#include <nn/ui2d/ui2d_ResourceAccessor.h>
#include <nn/ui2d/ui2d_ShaderInfo.h>
#include <nn/ui2d/ui2d_TextureInfo.h>
#include <nn/util/util_IntrusiveList.h>

namespace nn::gfx {
class ResTextureFile;
}

namespace eui {

class ArcResourceMgr;
class FontMgr;

/// Provides the resources of several layout archives.
class MultiArcResourceAccessor : public nn::ui2d::ResourceAccessor {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::ResourceAccessor)

    MultiArcResourceAccessor(const ArcResourceMgr* arc_resource_mgr, const FontMgr* font_mgr);
    ~MultiArcResourceAccessor() override;

    bool isArchiveAttached(void* archive);
    void attachArchive(void* archive, nn::gfx::ResTextureFile* textures);
    const void* findAnimationResource(const char* layout_name, const char* tag_name, u32* size);

    void RegisterTextureViewToDescriptorPool(RegisterTextureViewSlot callback,
                                             void* user_data) override;
    void UnregisterTextureViewFromDescriptorPool(UnregisterTextureViewSlot callback,
                                                 void* user_data) override;
    void Finalize(nn::gfx::Device* device) override;

    using ResourceAccessor::FindResourceByName;
    void* FindResourceByName(size_t* size, u32 type, const char* name) override;
    nn::font::Font* AcquireFont(nn::gfx::Device* device, const char* name) override;
    const nn::ui2d::TextureInfo* AcquireTexture(nn::gfx::Device* device, const char* name) override;
    const nn::ui2d::ShaderInfo* AcquireShader(nn::gfx::Device* device, const char* name) override;

    const ArcResourceMgr* getArcResourceMgr() const { return mArcResourceMgr; }

protected:
    bool LoadTexture(nn::ui2d::ResourceTextureInfo* info, nn::gfx::Device* device,
                     const char* name) override;
    bool LoadShader(nn::ui2d::ShaderInfo* info, nn::gfx::Device* device, const char* name) override;

private:
    struct ArchiveLink {
        explicit ArchiveLink(const void* archive) : extractor(archive) {}

        /* 0x00 */ nn::util::IntrusiveListNode node;
        /* 0x10 */ nn::ui2d::ArcExtractor extractor;
        /* 0x48 */ nn::gfx::ResTextureFile* textures = nullptr;
    };
    static_assert(sizeof(ArchiveLink) == 0x50);
    using ArchiveLinkList = nn::util::IntrusiveList<
        ArchiveLink, nn::util::IntrusiveListMemberNodeTraits<ArchiveLink, &ArchiveLink::node>>;

    struct TextureLink {
        explicit TextureLink(const char* texture_name);

        nn::ui2d::ResourceTextureInfo& getInfo() { return info; }

        /* 0x00 */ nn::util::IntrusiveListNode node;
        /* 0x10 */ nn::ui2d::ResourceTextureInfo info;
        /* 0x28 */ char* name = nullptr;
    };
    static_assert(sizeof(TextureLink) == 0x30);
    using TextureLinkList = nn::util::IntrusiveList<
        TextureLink, nn::util::IntrusiveListMemberNodeTraits<TextureLink, &TextureLink::node>>;

    /* 0x08 */ const ArcResourceMgr* mArcResourceMgr;
    /* 0x10 */ const FontMgr* mFontMgr;
    /* 0x18 */ nn::ui2d::ShaderContainer mShaders;
    /* 0x28 */ ArchiveLinkList mArchiveLinks;
    /* 0x38 */ TextureLinkList mTextureLinks;
};
static_assert(sizeof(MultiArcResourceAccessor) == 0x48);

}  // namespace eui
