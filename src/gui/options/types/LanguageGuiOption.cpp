//
// Created by zero on 12/17/26.
//

#include "Lodestone.App/gui/options/types/LanguageGuiOption.h"

#include <QDir>

#include "Lodestone.App/gui/widgets/OptionWidget.h"

void lodestone::app::gui::option::types::LanguageComboBox::changeEvent(QEvent *event) {
    if (event->type() == QEvent::LanguageChange && this->count() > 0) {
        this->setItemText(0, QCoreApplication::translate("lodestone::app::gui::option::types::LanguageGuiOption", "System Default"));
    }
    QComboBox::changeEvent(event);
}

QWidget * lodestone::app::gui::option::types::LanguageGuiOption::getWidget(QWidget *parent) {
    auto *comboBox = new LanguageComboBox(parent);

    comboBox->addItem(tr("System Default"), QString());

    const QDir translationsDir(QStringLiteral(":/rsrc/i18n"));
    const QStringList files = translationsDir.entryList({QStringLiteral("LodestoneApp_*.qm")}, QDir::Files);

    for (const QString &file : files) {
        QString code = file.mid(13);
        code.chop(3);

        const QLocale locale(code);
        QString label = locale.nativeLanguageName();
        if (!label.isEmpty()) {
            label[0] = label[0].toUpper();
        } else {
            label = code;
        }
        comboBox->addItem(label, locale.bcp47Name());
    }

    const QString savedCode = QString::fromStdString(this->get());
    if (const int idx = comboBox->findData(savedCode); idx >= 0) {
        comboBox->setCurrentIndex(idx);
    }

    QObject::connect(comboBox, &QComboBox::currentIndexChanged, comboBox, [this, comboBox](int index) {
        const std::string code = comboBox->itemData(index).toString().toStdString();
        this->set(code);
    });

    auto *optionWidget = new widgets::OptionWidget(this, parent);
    optionWidget->addCustomWidget(comboBox);
    return optionWidget;
}
