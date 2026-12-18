/** @file PathGuiOption.h
 *
 * @author DexrnZacAttack
 * @date 3/20/26
 * 
 * @device zPc-i2
 */
#ifndef LODESTONE_PATHGUIOPTION_H
#define LODESTONE_PATHGUIOPTION_H
#include "Lodestone.App/gui/options/GuiOption.h"

#include <QComboBox>
#include <QLabel>
#include <filesystem>
#include <QCoreApplication>

namespace lodestone::app::gui::option::types {
    class PathGuiOption : public GuiOptionWithPresets<std::filesystem::path> {
        Q_DECLARE_TR_FUNCTIONS(lodestone::app::gui::option::types::PathGuiOption)
    public:
        PathGuiOption(
            const std::function<QString()> &name,
            const std::function<QString()> &description,
            std::function<std::filesystem::path()> getter,
            std::function<void(std::filesystem::path)> setter,
            const std::initializer_list<std::filesystem::path> &presets
        ) : GuiOptionWithPresets(
            name,
            description,
            std::move(getter),
            std::move(setter),
            presets
        ) {
        }

        QWidget *getWidget(QWidget *parent = nullptr) override;
    };
}

#endif // LODESTONE_PATHGUIOPTION_H
