#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CCMotionStreak.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <algorithm>
#include <cmath>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(shipStreakFPSFix, ship-streak-fps-fix);

class $modify(ShipStreakMotionFix, CCMotionStreak) {
    struct Fields {
        bool m_isShipStreak = false;
        bool m_manuallyUpdated = false;
    };

    $override void update(float dt) {
        CCMotionStreak::update(dt);

        if (!s_shipStreakFPSFix || !m_fields->m_isShipStreak) return;

        // CCMotionStreak::update computes texDelta = 1.0f / m_uNuPoints, leaving the
        // head vertex at v = (N - 1) / N instead of 1.0f. At 60 FPS m_shipStreak only
        // has ~6-8 points, clipping ~12-17% of the bright leading edge of the flame.
        if (!m_bRepeatMode && m_uNuPoints > 1 && m_pTexCoords) {
            float texDelta = 1.0f / static_cast<float>(m_uNuPoints - 1);
            for (unsigned int i = 0; i < m_uNuPoints; ++i) {
                float v = texDelta * static_cast<float>(i);
                m_pTexCoords[i * 2].u = 0.0f;
                m_pTexCoords[i * 2].v = v;
                m_pTexCoords[i * 2 + 1].u = 1.0f;
                m_pTexCoords[i * 2 + 1].v = v;
            }
        }
    }
};

static void syncShipStreak(PlayerObject* player, float dt) {
    if (!player || !player->m_shipStreak) return;
    auto streak = static_cast<ShipStreakMotionFix*>(player->m_shipStreak);

    if (s_shipStreakFPSFix) {
        if (!streak->m_fields->m_manuallyUpdated) {
            // CCMotionStreak schedules update() at priority 0, which runs BEFORE
            // GJBaseGameLayer::update(dt) (timer-scheduled). That leaves m_shipStreak
            // permanently 1 frame behind the ship (up to ~10 units at 60 FPS 4x speed).
            streak->unscheduleUpdate();
            streak->m_fields->m_manuallyUpdated = true;
            if (streak->isRunning()) {
                streak->update(0.0f);
            }
            return;
        }
        if (streak->isRunning()) {
            streak->update(dt);
        }
    } else if (streak->m_fields->m_manuallyUpdated) {
        streak->scheduleUpdate();
        streak->m_fields->m_manuallyUpdated = false;
    }
}

class $modify(ShipStreakBGLFix, GJBaseGameLayer) {
    $override void update(float dt) {
        GJBaseGameLayer::update(dt);

        syncShipStreak(m_player1, dt);
        syncShipStreak(m_player2, dt);
    }
};

class $modify(ShipStreakPlayerFix, PlayerObject) {
    $override void setupStreak() {
        PlayerObject::setupStreak();

        auto old = m_shipStreak;
        if (!old) return;

        // PlayerObject::setupStreak creates m_shipStreak with fade ~0.096s (m_uMaxPoints = 35),
        // while updateTimeMod increases fade up to 0.117s without reallocating buffers,
        // causing point-buffer saturation above ~300 FPS. Also lower minSeg so slow speeds
        // at high FPS (e.g. 0.5x at 240+ FPS) don't skip frames.
        if (s_shipStreakFPSFix && old->m_uMaxPoints < 300) {
            auto parent = old->getParent();
            auto tex = old->getTexture();
            if (parent && tex) {
                float realFade = old->m_fFadeDelta > 0.0f ? (1.0f / old->m_fFadeDelta) : 0.1f;
                float origMinSeg = old->m_fMinSeg > 0.0f ? std::sqrt(old->m_fMinSeg) : 1.0f;
                float minSeg = std::min(origMinSeg, 0.25f);
                float stroke = old->m_fStroke;
                float maxSeg = old->m_fMaxSeg;
                bool dontOpacityFade = old->m_bDontOpacityFade;
                bool fastMode = old->m_bFastMode;
                bool stroking = old->m_bStroke;
                bool visible = old->isVisible();
                bool startPosInit = old->m_bStartingPositionInitialized;
                CCPoint posR = old->m_tPositionR;
                ccColor3B color = old->getColor();
                GLubyte opacity = old->getOpacity();
                ccBlendFunc blend = old->getBlendFunc();
                int zOrder = old->getZOrder();

                auto replacement = CCMotionStreak::create(1.0f, minSeg, stroke, color, tex);
                if (replacement) {
                    replacement->updateFade(realFade);
                    replacement->m_fMaxSeg = maxSeg;
                    replacement->m_bDontOpacityFade = dontOpacityFade;
                    replacement->m_bFastMode = fastMode;
                    replacement->m_bStartingPositionInitialized = startPosInit;
                    replacement->m_tPositionR = posR;
                    replacement->setOpacity(opacity);
                    replacement->setBlendFunc(blend);
                    replacement->setVisible(visible);
                    if (!stroking) {
                        replacement->stopStroke();
                    }

                    old->removeFromParentAndCleanup(true);
                    parent->addChild(replacement, zOrder);
                    m_shipStreak = replacement;
                }
            }
        }

        if (m_shipStreak) {
            auto ship = static_cast<ShipStreakMotionFix*>(m_shipStreak);
            ship->m_fields->m_isShipStreak = true;
        }
    }
};
