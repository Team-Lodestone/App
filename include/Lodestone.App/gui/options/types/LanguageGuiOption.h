//
// Created by zero on 12/17/26.
//

#ifndef LODESTONE_LANGUAGEGUIOPTION_H
#define LODESTONE_LANGUAGEGUIOPTION_H
#include <QComboBox>
#include <QCoreApplication>

#include "Lodestone.App/gui/options/GuiOption.h"

namespace lodestone::app::gui::option::types {
    class LanguageComboBox : public QComboBox {
    public:
        explicit LanguageComboBox(QWidget *parent = nullptr) : QComboBox(parent) {
        }

    protected:
        void changeEvent(QEvent *event) override;
    };

    class LanguageGuiOption : public GuiOption<std::string> {
        Q_DECLARE_TR_FUNCTIONS(lodestone::app::gui::option::types::LanguageGuiOption)
    public:
        LanguageGuiOption(
            const std::function<QString()> &name,
            const std::function<QString()> &description,
            std::function<std::string()> getter,
            std::function<void(std::string)> setter
        ) : GuiOption(
            name,
            description,
            std::move(getter),
            std::move(setter)
        ) {
        }

        QWidget *getWidget(QWidget *parent = nullptr) override;
    };
}

#endif //LODESTONE_LANGUAGEGUIOPTION_H
