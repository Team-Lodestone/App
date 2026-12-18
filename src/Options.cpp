/** @file Options.cpp
 *
 * @author DexrnZacAttack
 * @date 3/18/26
 * 
 * @device zPc-i2
 */
#include "Lodestone.App/Options.h"

#include "Lodestone.App/LodestoneApp.h"
#include "Lodestone.App/gui/options/GuiOptionRegistry.h"
#include "Lodestone.App/gui/options/types/PathGuiOption.h"
#include "Lodestone.App/util/Environment.h"

#include <QCoreApplication>

#include "Lodestone.App/gui/options/types/LanguageGuiOption.h"

namespace lodestone::app {
    Options::Options() {
        this->language = "en";
        this->extensionsPath = util::Environment::getStorageDirectory() / "extensions";
    }

    Options Options::fromJson(const nlohmann::json &json) {
        Options opt = Options::fromDefault();

        opt.setIfNonNull<std::string>(json, "language", [&opt](const std::string &path) {
            opt.language = path;
        });

        opt.setIfNonNull<std::string>(json, "extensionDirectory", [&opt](const std::string &path) {
            opt.extensionsPath = path;
        });

        return opt;
    }

    Options Options::fromJson(std::istream &stream) {
        return Options::fromJson(nlohmann::json::parse(stream));
    }

    nlohmann::json Options::toJson() const {
        nlohmann::json json;

        json["version"] = LodestoneApp::VERSION.toVersionString();
        json["language"] = this->language;
        json["extensionDirectory"] = this->extensionsPath.string();

        return json;
    }

    Options Options::fromDefault() {
        return Options();
    }

    void Options::registerGuiOptions(LodestoneApp &app) {
        this->m_guiOptions.putOption(
            common::registry::Identifier{"lodestone", "app/options/extension_directory"},
            new gui::option::types::PathGuiOption{
                [] {
                    return QCoreApplication::translate("Options", "Extensions Directory");
                },
                [] {
                    return QCoreApplication::translate(
                        "Options",
                        "The directory to look in for extensions\nRequires restart to apply."
                    );
                },
                [this]() -> std::filesystem::path {
                    return this->extensionsPath;
                },
                [this](const std::filesystem::path &value) {
                    this->extensionsPath = value;
                },
                {
                    util::Environment::getStorageDirectory() / "extensions",
#ifndef __APPLE__
                    util::Environment::getCurrentDirectory() / "extensions"
#endif
                }
            }
        );

        this->m_guiOptions.putOption(
            common::registry::Identifier{"lodestone", "app/options/language"},
            new gui::option::types::LanguageGuiOption{
                [] {
                    return QCoreApplication::translate("Options", "Language");
                },
                [] {
                    return QCoreApplication::translate(
                        "Options",
                        "The display language used by the application."
                    );
                },
                [this]() -> std::string {
                    return this->language;
                },
                [this, &app](const std::string &value) {
                    this->language = value;
                    app.setLanguage(
                        value.empty() ? QLocale() : QLocale(QString::fromStdString(value))
                    );
                }
            }
        );
    }
}
