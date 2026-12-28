#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// How a bullet should be shot.
// TODO: figure out what the remaining members are
struct BulletShootParams {
    BulletShootParams() = default;
    BulletShootParams(const BulletShootParams&) = default;
    /// Note that some members are not copied.
    BulletShootParams& operator=(const BulletShootParams& other);

    sead::Vector3f pos{0, 0, 0};
    sead::Vector3f _c{0, 0, 0};
    sead::Vector3f _18{0, 0, 0};
    sead::Vector3f _24{0, 0, 0};
    f32 _30 = 0;
    f32 _34 = 0;
    f32 _38 = 0;
    f32 _3c = 0;
    f32 _40 = 1.0;
    s32 _44 = 0;
    bool _48 = false;
    bool _49 = false;
    bool _4a = false;
    bool _4b = false;
    bool _4c = false;
    /// Whether _64 should be used to calculate the initial offset.
    bool _4d = false;
    bool _4e = false;
    void* _50 = nullptr;
    sead::Vector3f _58 = sead::Vector3f::zero;
    sead::Vector3f _64 = sead::Vector3f::zero;
    f32 _70 = -1.0;
};
KSYS_CHECK_SIZE_NX150(BulletShootParams, 0x78);

/// Arrows, rocks and other things that are shot by an actor.
class Bullet : public DynamicActor {
    SEAD_RTTI_OVERRIDE(Bullet, DynamicActor)
public:
    static ksys::act::BaseProc* construct(const CreateArg& arg, sead::Heap* heap);

    explicit Bullet(const CreateArg& arg);
    ~Bullet() override;

    // region Accessors for other systems
    static const ksys::act::BaseProcLink&
    getOwnerLink(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isFlag2SetMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isDamageScaleEnabled(const ksys::act::ActorLinkConstDataAccess& accessor);
    static f32 getDamageScale(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isReflectThrownBullet(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isHoldByOwner(const ksys::act::ActorLinkConstDataAccess& accessor,
                              const ksys::act::ActorLinkConstDataAccess& owner);
    static bool isHold(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isFittingOrShootingArrow(const ksys::act::ActorLinkConstDataAccess& accessor);

    // These functions do nothing if the bullet is not linked to `user`.
    /// @return the bullet if it is sleeping and linked to `user`, or null.
    static Bullet* getLinkedBullet(const ksys::act::ActorLinkConstDataAccess& accessor,
                                   ksys::act::BaseProc* user);
    static void setIsUseAtCollision(const ksys::act::ActorLinkConstDataAccess& accessor, bool on,
                                    ksys::act::BaseProc* user);
    static void setAttackPower(const ksys::act::ActorLinkConstDataAccess& accessor, s32 power,
                               ksys::act::BaseProc* user);
    static void setAttackAttr(const ksys::act::ActorLinkConstDataAccess& accessor, s32 attr,
                              ksys::act::BaseProc* user);
    static void setAttackType(const ksys::act::ActorLinkConstDataAccess& accessor, s32 type,
                              ksys::act::BaseProc* user);
    static void setCutGrassType(const ksys::act::ActorLinkConstDataAccess& accessor, s32 type,
                                ksys::act::BaseProc* user);
    static void setXLinkKey(const ksys::act::ActorLinkConstDataAccess& accessor,
                            const sead::SafeString& key, ksys::act::BaseProc* user);
    static void setRange(const ksys::act::ActorLinkConstDataAccess& accessor, f32 range,
                         ksys::act::BaseProc* user);
    static void setScaleTime(const ksys::act::ActorLinkConstDataAccess& accessor, f32 time,
                             ksys::act::BaseProc* user);
    static void setAttackTarget(const ksys::act::ActorLinkConstDataAccess& accessor, s32 target,
                                ksys::act::BaseProc* user);
    static void setAttackDirType(const ksys::act::ActorLinkConstDataAccess& accessor, s32 type,
                                 ksys::act::BaseProc* user);
    static void setGolemPartInitialIceMagic(const ksys::act::ActorLinkConstDataAccess& accessor,
                                            bool on, ksys::act::BaseProc* user);
    static void setGolemPartInitialBurn(const ksys::act::ActorLinkConstDataAccess& accessor,
                                        bool on, ksys::act::BaseProc* user);
    static void setTextureArrayIndex(const ksys::act::ActorLinkConstDataAccess& accessor, u32 index,
                                     ksys::act::BaseProc* user);
    static bool getMapUnitParam(const ksys::act::ActorLinkConstDataAccess& accessor, f32* value,
                                const sead::SafeString& key, ksys::act::BaseProc* user);
    static bool getMapUnitParam(const ksys::act::ActorLinkConstDataAccess& accessor,
                                sead::Vector3f* value, const sead::SafeString& key,
                                ksys::act::BaseProc* user);
    static void setAttackerMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                 ksys::act::Actor* attacker, ksys::act::BaseProc* user);
    static void setOwner(const ksys::act::ActorLinkConstDataAccess& accessor,
                         ksys::act::Actor* owner, ksys::act::BaseProc* user);
    static void setCF8(const ksys::act::ActorLinkConstDataAccess& accessor, f32 value,
                       ksys::act::BaseProc* user);
    static void setGravityFactor(const ksys::act::ActorLinkConstDataAccess& accessor, f32 factor,
                                 ksys::act::BaseProc* user);
    // endregion

    ksys::act::Actor* m31() override;
    ksys::act::Actor* m48() override;
    bool getChemicalPos(sead::Vector3f* pos, ksys::act::Chemical* chemical) override;
    void onEnterCalcInit() override;
    void postSensorCalc() override;
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    void updateMtxFromPhysics() override;
    virtual ksys::act::Actor* getOwner();

    void setAttackerMaybe(ksys::act::Actor* attacker);
    void setAttackerMaybe(const ksys::act::BaseProcLink& attacker);
    void setOwner(ksys::act::Actor* owner);
    void setOwner(const ksys::act::BaseProcLink& owner);
    void setShootParams(const BulletShootParams& params);

    bool shouldKeepOnShooterDeleteMaybe() const { return mBulletFlags.isOn(0x10); }

private:
    /// A link that can be changed by any thread. The change is applied during the next update.
    struct AsyncLink {
        struct Request {
            sead::CriticalSection cs;
            ksys::act::BaseProcLink link;
        };

        void applyRequest() {
            if (request.link.hasProc()) {
                link = request.link;
                request.link.reset();
            }
        }

        ksys::act::BaseProcLink link;
        Request request;
    };

    bool isArrow() const;
    bool isBeingShotByPlayer();

    /* 0xb90 */ ksys::act::BaseProcLink mAttackerMaybe;
    /* 0xba0 */ ksys::act::BaseProcLink mOwner;
    /* 0xbb0 */ ksys::act::BaseProcLink _bb0;
    /// The model of this actor is used to calculate the matrix.
    /* 0xbc0 */ ksys::act::BaseProcLink _bc0;
    /// The process that is allowed to control the bullet.
    /* 0xbd0 */ AsyncLink mUserLink;
    /* 0xc30 */ BulletShootParams mShootParams;
    /* 0xca8 */ void* _ca8 = nullptr;
    /// The offset between the position of the bullet and the position where it is displayed.
    /* 0xcb0 */ sead::Vector3f mModelOffset{0, 0, 0};
    /// How fast the offset is reduced.
    /* 0xcbc */ f32 mModelOffsetSpeed = 0.0;
    /* 0xcc0 */ f32 mDamageScale = 1.0;
    /* 0xcc4 */ sead::Matrix34f _cc4;
    /* 0xcf4 */ sead::BitFlag16 mBulletFlags;
    /* 0xcf8 */ f32 _cf8 = -1.0;
    /* 0xcfc */ f32 _cfc = 1.0;
};
KSYS_CHECK_SIZE_NX150(Bullet, 0xd00);

}  // namespace uking::act
