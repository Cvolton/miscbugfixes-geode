#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(shipStreakReverseFix, ship-streak-reverse-fix);

class $modify(ShipStreakReverseFix, PlayerObject) {
    $override void setPosition(CCPoint const& position) {
        PlayerObject::setPosition(position);

        if (!s_shipStreakReverseFix || !m_isShip || m_isPlatformer || !m_isGoingLeft) return;
        if (!m_shipStreak || !m_vehicleSprite || !m_mainLayer) return;
        auto* parent = m_shipStreak->getParent();
        if (!parent) return;

        CCPoint offset;
        switch (static_cast<int>(m_shipStreakType)) {
            case 2: offset = CCPoint(-8.0f, -3.0f); break;
            case 3: offset = CCPoint(-8.0f, -3.5f); break;
            case 4:
            case 5: offset = CCPoint(-14.0f, -3.0f); break;
            case 6: offset = CCPoint(-14.0f, -2.5f); break;
            default: offset = CCPoint(0.0f, 0.0f); break;
        }

        auto world = m_mainLayer->convertToWorldSpace(m_vehicleSprite->getPosition() + offset);
        m_shipStreak->setPosition(parent->convertToNodeSpace(world));
    }
};
