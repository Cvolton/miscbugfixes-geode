#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(spiderDashOrientationFix, spider-dash-orientation-fix);

class $modify(SpiderDashOrientationFix, PlayerObject) {
    $override void playSpiderDashEffect(CCPoint from, CCPoint to) {
        if (!s_spiderDashOrientationFix) {
            PlayerObject::playSpiderDashEffect(from, to);
            return;
        }

        auto* gm = GameManager::get();
        CCNode* objectLayer = (gm && gm->m_gameLayer) ? gm->m_gameLayer->m_objectLayer : nullptr;
        unsigned int prevCount = objectLayer ? objectLayer->getChildrenCount() : 0;

        if (!m_isSideways && m_isGoingLeft && gm && !gm->m_performanceMode) {
            to.x -= 12.0f;
        }

        PlayerObject::playSpiderDashEffect(from, to);

        if (!objectLayer || objectLayer->getChildrenCount() <= prevCount) return;

        auto* children = objectLayer->getChildren();
        auto* dashSprite = children ? typeinfo_cast<CCSprite*>(children->lastObject()) : nullptr;
        if (!dashSprite) return;

        bool flipY = m_isSideways
            ? (m_isGoingLeft != m_isUpsideDown)
            : (m_isGoingLeft == m_isUpsideDown);
        dashSprite->setFlipY(flipY);
    }
};
