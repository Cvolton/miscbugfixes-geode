#include <Geode/Geode.hpp>
#include <Geode/modify/StatsLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(statsLayerBgFix, stats-layer-bg-fix);

class $modify(StatsLayerBackgroundFix, StatsLayer) {
    $override void customSetup() {
        StatsLayer::customSetup();

        if (s_statsLayerBgFix && m_listLayer) {
            m_listLayer->setColor({0, 0, 0});
            m_listLayer->setOpacity(180);
        }
    }
};
