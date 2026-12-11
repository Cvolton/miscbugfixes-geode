#include <Geode/Geode.hpp>
#include <Geode/modify/GauntletSelectLayer.hpp>
#include <Geode/modify/LevelStatsInfoPopup.hpp>

using namespace geode::prelude;

class $modify(GauntletSelectLayer) {
    struct Fields {
        ListenerHandle m_leftListener;
        ListenerHandle m_leftGamepadListener;
        ListenerHandle m_rightListener;
        ListenerHandle m_rightGamepadListener;
    };

    bool init(int unused) {
        if(!GauntletSelectLayer::init(unused)) return false;

        this->addOnEnterCallback([this] {
            m_fields->m_leftListener = KeyboardInputEvent(enumKeyCodes::KEY_Left).listen([this](KeyboardInputData& data) {
                if(data.action == KeyboardInputData::Action::Press || data.action == KeyboardInputData::Action::Repeat) {
                    if(m_leftButton->isVisible()) GauntletSelectLayer::onPrev(m_leftButton);
                }
            });

            m_fields->m_leftGamepadListener = KeyboardInputEvent(enumKeyCodes::CONTROLLER_Left).listen([this](KeyboardInputData& data) {
                if(data.action == KeyboardInputData::Action::Press || data.action == KeyboardInputData::Action::Repeat) {
                    if(m_leftButton->isVisible()) GauntletSelectLayer::onPrev(m_leftButton);
                }
            });

            m_fields->m_rightListener = KeyboardInputEvent(enumKeyCodes::KEY_Right).listen([this](KeyboardInputData& data) {
                if(data.action == KeyboardInputData::Action::Press || data.action == KeyboardInputData::Action::Repeat) {
                    if(m_rightButton->isVisible()) GauntletSelectLayer::onNext(m_rightButton);
                }
            });

            m_fields->m_rightGamepadListener = KeyboardInputEvent(enumKeyCodes::CONTROLLER_Right).listen([this](KeyboardInputData& data) {
                if(data.action == KeyboardInputData::Action::Press || data.action == KeyboardInputData::Action::Repeat) {
                    if(m_rightButton->isVisible()) GauntletSelectLayer::onNext(m_rightButton);
                }
            });
        });

        this->addOnExitCallback([this] {
            m_fields->m_leftListener.destroy();
            m_fields->m_rightListener.destroy();
            m_fields->m_leftGamepadListener.destroy();
            m_fields->m_rightGamepadListener.destroy();
        });

        return true;
    }
};

class $modify(LevelStatsInfoPopup) {
    struct Fields {
        ListenerHandle m_leftListener;
        ListenerHandle m_leftGamepadListener;
        ListenerHandle m_rightListener;
        ListenerHandle m_rightGamepadListener;
    };

    bool init(GJGameLevel* level) {
        if(!LevelStatsInfoPopup::init(level)) return false;

        this->addOnEnterCallback([this] {
            m_fields->m_leftListener = KeyboardInputEvent(enumKeyCodes::KEY_Left).listen([this](KeyboardInputData& data) {
                if(data.action == KeyboardInputData::Action::Press || data.action == KeyboardInputData::Action::Repeat) {
                    if(m_prevButton->isVisible() && m_mainLayer->numberOfRunningActions() == 0) LevelStatsInfoPopup::onPrevPage(m_prevButton);
                }
            });

            m_fields->m_leftGamepadListener = KeyboardInputEvent(enumKeyCodes::CONTROLLER_Left).listen([this](KeyboardInputData& data) {
                if(data.action == KeyboardInputData::Action::Press || data.action == KeyboardInputData::Action::Repeat) {
                    if(m_prevButton->isVisible() && m_mainLayer->numberOfRunningActions() == 0) LevelStatsInfoPopup::onPrevPage(m_prevButton);
                }
            });

            m_fields->m_rightListener = KeyboardInputEvent(enumKeyCodes::KEY_Right).listen([this](KeyboardInputData& data) {
                if(data.action == KeyboardInputData::Action::Press || data.action == KeyboardInputData::Action::Repeat) {
                    if(m_nextButton->isVisible() && m_mainLayer->numberOfRunningActions() == 0) LevelStatsInfoPopup::onNextPage(m_nextButton);
                }
            });

            m_fields->m_rightGamepadListener = KeyboardInputEvent(enumKeyCodes::CONTROLLER_Right).listen([this](KeyboardInputData& data) {
                if(data.action == KeyboardInputData::Action::Press || data.action == KeyboardInputData::Action::Repeat) {
                    if(m_nextButton->isVisible() && m_mainLayer->numberOfRunningActions() == 0) LevelStatsInfoPopup::onNextPage(m_nextButton);
                }
            });
        });

        this->addOnExitCallback([this] {
            m_fields->m_leftListener.destroy();
            m_fields->m_rightListener.destroy();
            m_fields->m_leftGamepadListener.destroy();
            m_fields->m_rightGamepadListener.destroy();
        });

        return true;
    }
};