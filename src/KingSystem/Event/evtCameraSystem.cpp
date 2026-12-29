#include "KingSystem/Event/evtCameraSystem.h"
#include <basis/seadNew.h>
#include <gsys/gsysCameraAnimation.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Framework/frmLowPriorityRequest.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResourceCameraAnim.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::evt {

bool CameraSystem::isGameCameraAction(const sead::SafeString& action_name) {
    return action_name == "eraCamera" || action_name == "GameRomCamera";
}

bool CameraSystem::isCameraAnimAction(const sead::SafeString& action_name) {
    return action_name == "Demo_CameraAnim" || action_name == "Demo_CameraAnimFlow" ||
           action_name == "Demo_AnimFlowForMapTower" || action_name == "Demo_CameraAnimFlowAbs";
}

// NON_MATCHING: the twist, fovy and frame of the CameraAnimFlowPlayer are stored in a different
// order
CameraSystem::CameraSystem(sead::Heap* heap) {
    mHeap = heap;
    _280 = sead::Matrix34f::ident;
    mFlowPlayer = new (heap, std::nothrow_t()) CameraAnimFlowPlayer;
}

bool CameraSystem::parseResources(void*) {
    bool success = true;
    for (s32 i = 0; i < mNumResources; ++i) {
        auto& handle = mHandles[i];
        handle.parseResource(nullptr);
        success &= handle.isSuccess();
    }
    mStatus = success ? Status::Loaded : Status::Failed;
    return true;
}

CameraSystem::~CameraSystem() {
    mNames.freeBuffer();
    mHandles.freeBuffer();

    if (Manager::instance() && !Manager::instance()->is1d118() && Manager::instance()->get1d100() &&
        Manager::instance()->get1d100()->getCameraAnim() == &mPlayer) {
        Manager::instance()->get1d100()->setCameraAnim(nullptr, sead::Matrix34f::ident);
    }

    if (mFlowPlayer)
        delete mFlowPlayer;
}

bool CameraSystem::finishLoad() {
    if (mStatus == Status::Loading) {
        bool ready = true;
        for (s32 i = 0; i < mNumResources; ++i)
            ready &= mHandles[i].isReadyOrNeedsParse();

        if (ready) {
            mStatus = Status::Parsing;
            LowPrioThreadMgr::Request request;
            request.flags = 4;
            request.delegate = &mParseDelegate;
            request.lane_id = 2;
            frm::submitLowPriorityRequest(request);
        }
    }
    return mStatus != Status::Loading && mStatus != Status::Parsing;
}

void CameraSystem::init(const char* event_name, const al::ByamlIter& event_info,
                        res::Handle* pack_handle) {
    sead::FixedSafeString<128> directory;
    directory.format("Camera/%s", event_name);
    mEventName = event_name;

    al::ByamlIter cameras;
    if (!event_info.tryGetIterByKey(&cameras, "camera"))
        return;

    const s32 num_cameras = cameras.getSize();
    mHandles.tryAllocBuffer(num_cameras, mHeap);
    mNames.tryAllocBuffer(num_cameras, mHeap);
    mNumResources = 0;
    for (s32 i = 0; i < num_cameras; ++i) {
        al::ByamlIter camera;
        cameras.tryGetIterByIndex(&camera, i);
        const char* file_c;
        camera.tryGetStringByKey(&file_c, "file");
        const sead::SafeString file = file_c;
        const s32 extension_idx = file.findIndex(".");
        mNames[mNumResources].copy(file, extension_idx);

        sead::FixedSafeString<128> path;
        path.format("%s/%s", directory.cstr(), file.cstr());

        res::LoadRequest request;
        request.mRequester = "CameraSystem";
        request.mPackHandle = pack_handle;
        request._22 = true;
        mHandles[mNumResources].requestLoad(path, &request);
        ++mNumResources;
    }
    mStatus = Status::Loading;
}

bool CameraSystem::play(const sead::SafeString& name, const sead::Matrix34f& mtx) {
    if (mStatus != Status::Loaded)
        return false;

    for (s32 i = 0; i < mNumResources; ++i) {
        if (name != mNames[i])
            continue;

        auto* camera = Manager::instance()->is1d118() ? nullptr : Manager::instance()->get1d100();
        auto* resource = sead::DynamicCast<res::CameraAnim>(mHandles[i].getResource());
        if (resource->getAnimation()) {
            resource->getAnimation()->setBaseMtx(sead::Matrix34f::ident);
            mPlayer.setAnimation(resource->getAnimation());
        } else if (resource->getAnimFlow()) {
            mFlowPlayer->setFlow(resource->getAnimFlow());
            mFlowPlayer->setBaseMtx(sead::Matrix34f::ident);
            mPlayer.setFlowPlayer(mFlowPlayer);
        }
        _280 = mtx;
        camera->setCameraAnim(&mPlayer, _280);
        return true;
    }
    return false;
}

}  // namespace ksys::evt
