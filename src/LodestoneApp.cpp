/** @file LodestoneApp.cpp
*
 * @author DexrnZacAttack
 * @date 3/11/26
 *
 * @device zPc-i2
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */
#include "Lodestone.App/LodestoneApp.h"

#include "Lodestone.App/options/manager/NativeOptionsManager.h"
#include "Lodestone.App/util/Environment.h"

#include <print>
#include <string>

#include <BinaryIO/Exports.h>
#include "Lodestone.Common/LodestoneCommon.h"
#include "Lodestone.Common/event/Cancellable.h"
#include "Lodestone.Core/loader/ExtensionLoader.h"

#include <QFile>
#include <QMouseEvent>
#include <QStyleFactory>

#include "Lodestone.App/loader/QtNativeExtensionLoader.h"

#ifdef __EMSCRIPTEN__
#ifndef BUILD_SHARED_LIBS
    // ReSharper disable once CppUnusedIncludeDirective
    #include "Lodestone.App/EmscriptenHooks.h"
#endif
#endif

namespace lodestone::app {
    LodestoneApp::LodestoneApp(int argc, char *argv[], core::Lodestone *core) : m_core(core), m_optionsManager(nullptr),
                                                                                m_application(argc, argv), m_window(this) {
    }

    void LodestoneApp::initialize() {
        std::println("Lodestone.App {}", std::string(VERSION));

        QCoreApplication::setOrganizationName("Team Lodestone");
        QCoreApplication::setApplicationName("Project Lodestone");
        QCoreApplication::setApplicationVersion(QString::fromUtf8(LodestoneApp::VERSION.toVersionString()));
#ifndef __APPLE__
        QGuiApplication::setWindowIcon(QIcon(":/assets/icons/icon.ico"));
#endif
        QGuiApplication::setDesktopFileName("io.github.team-lodestone.Lodestone");

        if (QFile stylesheet(":/qt/main.qss"); stylesheet.open(QFile::ReadOnly | QFile::Text)) {
            this->m_application.setStyleSheet(QString::fromUtf8(stylesheet.readAll()));
        }

        //init filesystem garbage
        std::array<std::filesystem::path, 2> requiredDirectories = {{
            util::Environment::getConfigDirectory(),
            util::Environment::getStorageDirectory()
        }};

        std::ranges::for_each(requiredDirectories, [](const std::filesystem::path &p) {
            if (!std::filesystem::exists(p)) {
                std::filesystem::create_directories(p);
            }
        });

        this->m_optionsManager = new options::manager::NativeOptionsManager();
        this->m_optionsManager->optionsLoadedEvent.subscribe([] {
           std::println("Loaded options");
        });

        this->m_optionsManager->optionsSavedEvent.subscribe([] {
           std::println("Saved options");
        });

        this->m_optionsManager->backup();
        this->m_optionsManager->load(*this);

        const std::string &savedLang = this->m_optionsManager->options().language;
        this->setLanguage(savedLang.empty() ? QLocale() : QLocale(QString::fromStdString(savedLang)));

        this->m_optionsManager->save();

        std::println("== Libraries ==");
        std::println("{}", lodestone::common::lodestone_get_library_string());
        std::println("{}", bio::bio_get_library_string());

        this->loadExtensions();
    }

    void LodestoneApp::run() {
        this->m_window.resize(800, 600);
        this->m_window.show();

        this->m_application.exec();

        this->stop();
    }

    void LodestoneApp::loadExtensions() {
        std::print("== Loading extensions ==\n");

        QtNativeExtensionLoader l(this, this->options().extensionsPath, this->m_core);

#ifdef __EMSCRIPTEN__
#ifndef BUILD_SHARED_LIBS
        EmscriptenHooks::loadStaticExtensions(this);
#endif
#endif

        l.extensionLoadingEvent += [](common::event::Cancellable &/*cancellable*/, const std::filesystem::path &p) {
            std::println("Initializing extension '{}'", p.generic_string());
        };

        l.extensionLoadedEvent += [this](const core::LodestoneExtension *ext) {
            std::println("Initialized extension '{}' {}", ext->getIdentifier(), ext->getVersion().toString());
            emit this->extensionInitialized(ext);
        };

        l.load();

        std::println("Loaded {} extensions", this->m_core->getExtensions().size());
        std::println("Loaded {} plugins", l.m_extensions.size());
    }

    void LodestoneApp::stop() {
        this->m_optionsManager->save();

        this->m_application.quit();
    }

    std::filesystem::path LodestoneApp::getOptionsPath() {
        return util::Environment::getConfigDirectory() / "options.json";
    }

    Options & LodestoneApp::options() const {
        return this->m_optionsManager->options();
    }

    QString LodestoneApp::applicationDirPath() const {
        return this->m_application.applicationDirPath();
    }

    void LodestoneApp::notifyPluginInitialized(const LodestoneAppExtension *plugin) {
        emit this->pluginInitialized(plugin);
    }

    void LodestoneApp::setLanguage(const QLocale &locale) {
        if (this->m_baseTranslator.isEmpty()) {
            if (this->m_baseTranslator.load(QLocale(QLocale::English), QStringLiteral("LodestoneApp"), QStringLiteral("_"), QStringLiteral(":/rsrc/i18n"))) {
                this->m_application.installTranslator(&this->m_baseTranslator);
            }
        }

        this->m_application.removeTranslator(&this->m_localeTranslator);

        if (locale.language() != QLocale::English || locale.territory() != QLocale::UnitedStates) {
            if (this->m_localeTranslator.load(locale, QStringLiteral("LodestoneApp"), QStringLiteral("_"), QStringLiteral(":/rsrc/i18n"))) {
                this->m_application.installTranslator(&this->m_localeTranslator);
            }
        }
    }
} // app

int main(const int argc, char *argv[]) {
    lodestone::app::LodestoneApp app(argc, argv, lodestone::core::Lodestone::getInstance());
    app.initialize();
    app.run();

    return 0;
}