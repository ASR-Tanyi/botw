#include "eui/euiMultiArcResourceAccessor.h"
#include <nn/ui2d/ui2d_Layout.h>
#include <nn/util.h>
#include <prim/seadStringBuilder.h>
#include "eui/euiFontMgr.h"
#include "eui/euiListUtil.h"
#include "eui/euiUtil.h"

namespace eui {

using nn::ui2d::Layout;

static void* GetArchiveFile(nn::ui2d::ArcFileInfo* info, nn::ui2d::ArcExtractor* extractor,
                            const char* path) {
    const s32 id = extractor->ConvertPathToEntryId(path);
    if (id < 0)
        return nullptr;
    return extractor->GetFileFast(info, id);
}

MultiArcResourceAccessor::MultiArcResourceAccessor(const ArcResourceMgr* arc_resource_mgr,
                                                   const FontMgr* font_mgr)
    : mArcResourceMgr(arc_resource_mgr), mFontMgr(font_mgr) {}

MultiArcResourceAccessor::~MultiArcResourceAccessor() {
    for (auto it = mTextureLinks.begin(); it != mTextureLinks.end();) {
        auto* link = &*it++;
        Layout::FreeMemory(link->name);
        Layout::FreeMemory(link);
    }
    for (auto it = mArchiveLinks.begin(); it != mArchiveLinks.end();) {
        auto* link = &*it++;
        link->~ArchiveLink();
        Layout::FreeMemory(link);
    }
}

bool MultiArcResourceAccessor::isArchiveAttached(void* archive) {
    for (auto& link : mArchiveLinks) {
        if (link.extractor.GetArchive() == archive)
            return true;
    }
    return false;
}

void MultiArcResourceAccessor::attachArchive(void* archive, nn::gfx::ResTextureFile* textures) {
    auto* link = Layout::AllocateAndConstruct<ArchiveLink>(archive);
    link->textures = textures;
    mArchiveLinks.push_front(*link);
}

const void* MultiArcResourceAccessor::findAnimationResource(const char* layout_name,
                                                            const char* tag_name, u32* size) {
    sead::FixedStringBuilder<256> path;

    // The animation must be in the archive that contains the layout.
    nn::ui2d::ArcExtractor* extractor;
    if (mArchiveLinks.size() == 1) {
        extractor = &mArchiveLinks.front().extractor;
    } else {
        path.copy("blyt/", 5);
        path.append(layout_name, -1);
        path.append(".bflyt", 6);
        extractor = nullptr;
        for (auto& link : mArchiveLinks) {
            nn::ui2d::ArcFileInfo info{};
            if (GetArchiveFile(&info, &link.extractor, path.cstr())) {
                extractor = &link.extractor;
                break;
            }
        }
        if (!extractor)
            return nullptr;
    }

    path.copy("anim/", 5);
    path.append(layout_name, -1);
    path.append("_", 1);
    path.append(tag_name, -1);
    path.append(".bflan", 6);
    nn::ui2d::ArcFileInfo info{};
    const void* file = GetArchiveFile(&info, extractor, path.cstr());
    if (!file)
        return nullptr;
    if (size)
        *size = info.length;
    return file;
}

void* MultiArcResourceAccessor::FindResourceByName(size_t* size, u32 type, const char* name) {
    sead::FixedStringBuilder<256> path;
    {
        const char type_name[] = {char(type >> 24), char(type >> 16), char(type >> 8), char(type),
                                  '\0'};
        path.copy(type_name, 4);
    }
    path.append("/", 1);
    path.append(name, -1);

    for (auto& link : mArchiveLinks) {
        nn::ui2d::ArcFileInfo info{};
        if (void* file = GetArchiveFile(&info, &link.extractor, path.cstr())) {
            if (size)
                *size = info.length;
            return file;
        }
    }
    return nullptr;
}

nn::font::Font* MultiArcResourceAccessor::AcquireFont(nn::gfx::Device* device, const char* name) {
    return const_cast<nn::font::Font*>(mFontMgr->tryGetFont(name));
}

const nn::ui2d::TextureInfo* MultiArcResourceAccessor::AcquireTexture(nn::gfx::Device* device,
                                                                      const char* name) {
    for (auto& link : mTextureLinks) {
        if (IsEqualName(name, link.name, 128))
            return &link.info;
    }

    auto* link = Layout::AllocateAndConstruct<TextureLink>(name);
    mTextureLinks.push_front(*link);
    LoadTexture(&link->info, device, name);
    return &link->info;
}

const nn::ui2d::ShaderInfo* MultiArcResourceAccessor::AcquireShader(nn::gfx::Device* device,
                                                                    const char* name) {
    if (const auto* shader = mShaders.FindShaderByName(name))
        return shader;

    auto* shader = mShaders.RegisterShader(name, false);
    if (shader)
        LoadShader(shader, device, name);
    return shader;
}

void MultiArcResourceAccessor::RegisterTextureViewToDescriptorPool(RegisterTextureViewSlot callback,
                                                                   void* user_data) {
    for (auto& link : mTextureLinks) {
        if (!link.getInfo().IsTextureDescriptorSlotValid()) {
            callback(
                reinterpret_cast<nn::gfx::DescriptorSlot*>(&link.info.GetTextureDescriptorSlot()),
                *link.getInfo().GetTextureView(), user_data);
        }
    }
}

void MultiArcResourceAccessor::UnregisterTextureViewFromDescriptorPool(
    UnregisterTextureViewSlot callback, void* user_data) {
    for (auto& link : mTextureLinks) {
        callback(
            reinterpret_cast<nn::gfx::DescriptorSlot*>(&link.getInfo().GetTextureDescriptorSlot()),
            *link.getInfo().GetTextureView(), user_data);
        link.getInfo().ResetTextureDescriptorSlot();
    }
}

void MultiArcResourceAccessor::Finalize(nn::gfx::Device* device) {
    for (auto& link : mTextureLinks)
        link.getInfo().Finalize(device);
    mShaders.Finalize(device);
    ResourceAccessor::Finalize(device);
}

bool MultiArcResourceAccessor::LoadTexture(nn::ui2d::ResourceTextureInfo* info,
                                           nn::gfx::Device* device, const char* name) {
    for (auto& link : mArchiveLinks) {
        if (!link.textures)
            continue;

        const auto& container = link.textures->ToData().textureContainerData;
        const s32 idx = container.pTextureDic.Get()->FindIndex(name);
        if (idx != nn::util::ResDic::Npos) {
            return nn::ui2d::LoadTexture(info, device, container.pTexturePtrArray.Get()[idx].Get());
        }
    }
    return false;
}

bool MultiArcResourceAccessor::LoadShader(nn::ui2d::ShaderInfo* info, nn::gfx::Device* device,
                                          const char* name) {
    s32 primary;
    s32 secondary;
    if (nn::ui2d::ConvertArchiveShaderNameToBlends(&primary, &secondary, name)) {
        for (auto& link : mArchiveLinks) {
            nn::ui2d::ArcFileInfo file_info{};
            void* shader = GetArchiveFile(&file_info, &link.extractor, "bgsh/__ArchiveShader.bnsh");
            if (!shader || file_info.length == 0)
                continue;
            const void* table =
                GetArchiveFile(&file_info, &link.extractor, "bgsh/__ArchiveShader.bushvt");
            if (!table || file_info.length == 0)
                continue;

            if (nn::ui2d::SearchShaderVariationIndexFromTable(table, primary, secondary) != -1) {
                nn::ui2d::LoadArchiveShader(info, device, shader, table, nullptr, 0, 0);
                return true;
            }
        }
        return false;
    }

    char path[256];
    nn::util::SNPrintf(path, sizeof(path), "ArchiveShader-%s.bnsh", name);
    size_t size = 0;
    void* shader = FindResourceByName(&size, 'bgsh', path);
    if (!shader && size == 0)
        return false;

    nn::ui2d::LoadArchiveShader(info, device, shader, nullptr, nullptr, 0, 0);
    return true;
}

MultiArcResourceAccessor::TextureLink::TextureLink(const char* texture_name) {
    const sead::SafeString src = texture_name;
    const s32 size = src.calcLength() + 1;
    name = static_cast<char*>(Layout::AllocateMemory(size));
    sead::BufferedSafeString(name, size).copy(src);
}

}  // namespace eui
