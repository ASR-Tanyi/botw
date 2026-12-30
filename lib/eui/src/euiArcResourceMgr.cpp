#include "eui/euiArcResourceMgr.h"
#include <filedevice/seadFileDeviceMgr.h>
#include <filedevice/seadPath.h>
#include <nn/gfx/detail/gfx_ResShaderImpl.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include <nn/gfx/gfx_MemoryPoolInfo.h>
#include <nn/gfx/gfx_ResShader.h>
#include <nn/gfx/gfx_ResTexture.h>
#include <nn/gfx/gfx_Shader.h>
#include <nn/ui2d/ui2d_ArcExtractor.h>
#include <resource/seadResource.h>
#include <resource/seadResourceMgr.h>
#include "eui/euiUtil.h"

namespace eui {

namespace {

using MemoryPool = nn::gfx::detail::MemoryPoolImpl<nn::gfx::DefaultApi>;
using Shader = nn::gfx::detail::ShaderImpl<nn::gfx::DefaultApi>;

/// The data that ResShaderContainerData::pShaderBinaryPool points to.
struct ShaderBinaryPool {
    u8 _0[0x20];
    nn::util::BinTPtr<MemoryPool> pMemoryPool;
};

/// Creates the memory pool that contains the textures.
void InitializeMemoryPool(nn::gfx::ResTextureFile* file) {
    auto& container = file->ToData().textureContainerData;
    if (static_cast<MemoryPool*>(container.pTextureMemoryPool.Get())->ToData()->state != 0)
        return;

    auto* device = GetGfxDevice();
    nn::gfx::MemoryPoolInfo pool_info;
    pool_info.SetMemoryPoolProperty(0x21);
    // The textures come after the header of the block.
    auto* block = static_cast<nn::util::BinaryBlockHeader*>(container.pTextureData.Get());
    pool_info.SetPoolMemory(block + 1, block->GetBlockSize() - sizeof(*block));
    static_cast<MemoryPool*>(container.pTextureMemoryPool.Get())->Initialize(device, pool_info);
    container.pCurrentMemoryPool = container.pTextureMemoryPool;
    container.memoryPoolOffsetBase = 0;
}

nn::gfx::ResShaderContainer* GetShaderContainer(nn::gfx::ResShaderFile* file) {
    return reinterpret_cast<nn::gfx::ResShaderContainer*>(
        file->GetBinaryFileHeader()->GetFirstBlock());
}

}  // namespace

/// Creates a single resource that is part of the factory. The data of the file is not freed along
/// with the resource.
class ArcResourceMgr::OneTimeBinaryResourceFactory : public sead::DirectResourceFactoryBase {
    SEAD_RTTI_OVERRIDE(OneTimeBinaryResourceFactory, sead::DirectResourceFactoryBase)
public:
    OneTimeBinaryResourceFactory() = default;
    ~OneTimeBinaryResourceFactory() override = default;

    sead::DirectResource* newResource_(sead::Heap* heap, s32 alignment) override {
        mIsUsed = true;
        return new (&mResource) sead::DirectResource;
    }

private:
    std::aligned_storage_t<sizeof(sead::DirectResource), alignof(sead::DirectResource)> mResource;
    bool mIsUsed = false;
};

ArcResourceMgr::ArcResourceMgr() {
    mResources.initOffset(ArcResource::getListNodeOffset());
}

ArcResourceMgr::~ArcResourceMgr() = default;

void ArcResourceMgr::loadArchivesInDirectory(sead::Heap* heap, const sead::SafeString& path) {
    sead::FixedSafeString<256> path_no_drive;
    auto* device = sead::FileDeviceMgr::instance()->findDeviceFromPath(path, &path_no_drive);

    sead::DirectoryHandle handle;
    if (!device->tryOpenDirectory(&handle, path_no_drive))
        return;

    sead::DirectoryEntry entry;
    while (handle.read(&entry, 1) != 0) {
        if (entry.is_directory)
            continue;
        loadArchive(heap, sead::FormatFixedSafeString<256>("%s/%s", path_no_drive.cstr(),
                                                           entry.name.cstr()));
    }
}

void ArcResourceMgr::loadArchive(sead::Heap* heap, const sead::SafeString& path) {
    sead::ResourceMgr::LoadArg arg;
    OneTimeBinaryResourceFactory factory;
    bool has_tried_create_with_decomp = false;
    arg.path = path;
    arg.instance_heap = heap;
    arg.load_data_heap = heap;
    arg.instance_alignment = 4;
    arg.load_data_alignment = 0x1000;
    arg.factory = &factory;
    arg.has_tried_create_with_decomp = &has_tried_create_with_decomp;
    auto* resource = sead::DynamicCast<sead::DirectResource>(
        sead::ResourceMgr::instance()->tryLoad(arg, "", nullptr));
    if (!resource)
        return;

    sead::FixedSafeString<64> name;
    sead::Path::getBaseFileName(&name, path);
    mResources.pushBack(new (heap) ArcResource(this, name, resource->getRawData()));
}

void* ArcResourceMgr::findArchiveData(const sead::SafeString& name) const {
    for (const auto& resource : mResources) {
        if (resource.getName() == name)
            return resource.getData();
    }
    return nullptr;
}

ArcResourceMgr::ArcResource* ArcResourceMgr::findArcResource(const sead::SafeString& name) const {
    for (auto& resource : mResources) {
        if (resource.getName() == name)
            return &resource;
    }
    return nullptr;
}

void ArcResourceMgr::unloadAllArchives() {
    for (auto& resource : mResources.robustRange()) {
        void* data = resource.getData();
        delete &resource;
        sead::FileDeviceMgr::instance()->unload(static_cast<u8*>(data));
    }
}

void ArcResourceMgr::addArchiveToList(ArcResource* resource) {
    mResources.pushBack(resource);
}

void ArcResourceMgr::eraseArchiveFromList(ArcResource* resource) {
    mResources.erase(resource);
}

void ArcResourceMgr::finalizeInitializedShaderResource(void* archive) {
    nn::ui2d::ArcExtractor extractor(archive);
    auto* device = GetGfxDevice();
    const s32 num_files = extractor.GetFileCount();
    for (s32 i = 0; i < num_files; ++i) {
        void* data = extractor.GetFileFast(nullptr, i);
        if (*static_cast<const s32*>(data) != nn::gfx::ResShaderFile::Signature)
            continue;

        auto* file = nn::gfx::ResShaderFile::ResCast(data);
        const s32 num_variations = GetShaderContainer(file)->GetShaderVariationCount();
        for (s32 j = 0; j < num_variations; ++j) {
            auto* program = GetShaderContainer(file)->GetResShaderVariation(j)->GetResShaderProgram(
                nn::gfx::ShaderCodeType_Binary);
            auto* shader = static_cast<Shader*>(program->ToData().pObj.Get());
            if (shader->ToData()->state != 0)
                shader->Finalize(device);
        }

        auto* container = GetShaderContainer(file);
        auto* pool = static_cast<ShaderBinaryPool*>(container->ToData().pShaderBinaryPool.Get());
        if (pool->pMemoryPool.Get()->ToData()->state == MemoryPool::DataType::State_Initialized)
            nn::gfx::detail::ResShaderContainerImpl::Finalize<nn::gfx::DefaultApi>(container,
                                                                                   device);
    }
}

ArcResourceMgr::ArcResource::ArcResource(ArcResourceMgr* mgr, const sead::SafeString& name,
                                         void* data)
    : mMgr(mgr), mName(name), mData(data) {
    nn::ui2d::ArcExtractor extractor(data);
    nn::ui2d::ArcFileInfo info{};
    const s32 id = extractor.ConvertPathToEntryId("timg/__Combined.bntx");
    if (id < 0)
        return;
    void* file = extractor.GetFileFast(&info, id);
    if (!file || info.length == 0)
        return;

    mTextureFile = nn::gfx::ResTextureFile::ResCast(file);
    InitializeMemoryPool(mTextureFile);
}

ArcResourceMgr::ArcResource::~ArcResource() {
    if (mTextureFile) {
        auto& container = mTextureFile->ToData().textureContainerData;
        if (container.pCurrentMemoryPool.Get() == container.pTextureMemoryPool.Get())
            static_cast<MemoryPool*>(container.pCurrentMemoryPool.Get())->Finalize(GetGfxDevice());
        container.pCurrentMemoryPool.Set(nullptr);
    }
    if (mData)
        finalizeInitializedShaderResource(mData);
    mMgr->eraseArchiveFromList(this);
}

}  // namespace eui
