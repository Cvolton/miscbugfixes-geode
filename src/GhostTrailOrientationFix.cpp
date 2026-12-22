#include <Geode/Geode.hpp>
#include <Geode/modify/GhostTrailEffect.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(ghostTrailOrientationFix, ghost-trail-orientation-fix);

class $modify(GhostTrailOrientationFix, GhostTrailEffect) {
    $override void trailSnapshot(float dt) {
        if (!s_ghostTrailOrientationFix || !m_playerObject || !m_iconSprite || !m_playerObject->m_mainLayer) {
            GhostTrailEffect::trailSnapshot(dt);
            return;
        }

        auto* mainLayer = m_playerObject->m_mainLayer;
        if (m_iconSprite->getParent() != mainLayer) {
            GhostTrailEffect::trailSnapshot(dt);
            return;
        }

        CCNode* parent = m_objectLayer ? static_cast<CCNode*>(m_objectLayer) : m_playerObject->getParent();
        unsigned int prevCount = parent ? parent->getChildrenCount() : 0;

        GhostTrailEffect::trailSnapshot(dt);

        if (!parent || parent->getChildrenCount() <= prevCount) return;

        auto* children = parent->getChildren();
        auto* ghost = children ? typeinfo_cast<CCSprite*>(children->lastObject()) : nullptr;
        if (!ghost) return;

        float sxP = m_playerObject->getScaleX() < 0.0f ? -1.0f : 1.0f;
        float syP = m_playerObject->getScaleY() < 0.0f ? -1.0f : 1.0f;
        float sxM = mainLayer->getScaleX() < 0.0f ? -1.0f : 1.0f;
        float syM = mainLayer->getScaleY() < 0.0f ? -1.0f : 1.0f;
        float sxI = m_iconSprite->getScaleX() < 0.0f ? -1.0f : 1.0f;
        float syI = m_iconSprite->getScaleY() < 0.0f ? -1.0f : 1.0f;

        float sp = sxP * syP;
        float sm = sxM * syM;

        float finalRot = m_playerObject->getRotation()
            + sp * mainLayer->getRotation()
            + sp * sm * m_iconSprite->getRotation();

        float wantEffX = sxP * sxM * sxI * (m_iconSprite->isFlipX() ? -1.0f : 1.0f);
        float wantEffY = syP * syM * syI * (m_iconSprite->isFlipY() ? -1.0f : 1.0f);

        float ghostSgnX = ghost->getScaleX() < 0.0f ? -1.0f : 1.0f;
        float ghostSgnY = ghost->getScaleY() < 0.0f ? -1.0f : 1.0f;

        ghost->setRotation(finalRot);
        ghost->setFlipX((ghostSgnX * wantEffX) < 0.0f);
        ghost->setFlipY((ghostSgnY * wantEffY) < 0.0f);
    }
};
