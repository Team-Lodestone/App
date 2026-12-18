/** @file Screen.cpp
 *
 * @author DexrnZacAttack
 * @date 3/18/26
 * 
 * @device zPc-i2
 */
#include "Lodestone.App/gui/screen/Screen.h"

#include <QEvent>

namespace lodestone::app::gui::screen {
    Screen::Screen(LodestoneApp *app, QWidget *parent) : QWidget(parent), m_app(app) {}

    std::optional<QIcon> Screen::getIcon() {
        return std::nullopt;
    }

    void Screen::bindTranslation(std::function<void()> updater) {
        updater();
        this->m_retranslators.push_back(std::move(updater));
    }

    void Screen::changeEvent(QEvent *event) {
        if (event->type() == QEvent::LanguageChange) {
            for (const auto &fn : this->m_retranslators) {
                fn();
            }
        }
        QWidget::changeEvent(event);
    }
}
