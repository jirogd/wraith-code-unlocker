#include <Geode/Geode.hpp>
#include <Geode/modify/SecretLayer6.hpp>
#include <algorithm>
#include <cctype>
#include <string>

using namespace geode::prelude;

class $modify(WraithCodeLayer, SecretLayer6) {
    void onSubmit(CCObject* sender) {
        if (m_textInput) {
            std::string input = m_textInput->getString();

            std::string normalized;
            for (unsigned char c : input) {
                if (!std::isspace(c)) {
                    normalized.push_back(static_cast<char>(std::tolower(c)));
                }
            }

            if (normalized == "gdawards") {
                auto gm = GameManager::sharedState();

                gm->unlockIcon(485, IconType::Cube);
                gm->reportAchievementWithID("geometry.dash.icon.485", 100, false);

                m_textInput->setString("");

                if (auto popup = ItemInfoPopup::create(485, UnlockType::Cube)) {
                    popup->show();
                } else {
                    FLAlertLayer::create(
                        "Wraith Code Unlocker",
                        "Unlocked <cg>Cube 485</c>!",
                        "OK"
                    )->show();
                }

                return;
            }
        }

        SecretLayer6::onSubmit(sender);
    }
};
