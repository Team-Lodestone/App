/** @file GuiOption.h
 *
 * @author DexrnZacAttack
 * @date 3/18/26
 * 
 * @device zPc-i2
 */
#ifndef LODESTONE_GUIOPTION_H
#define LODESTONE_GUIOPTION_H
#include <filesystem>
#include <QWidget>
#include <functional>

namespace lodestone::app::gui::option {
    template<typename T>
    class GuiOption;

    class IGuiOption {
    public:
        virtual ~IGuiOption() = default;

        explicit IGuiOption(
            const std::function<QString()> &name,
            const std::function<QString()> &description
        ) : m_displayName(name), m_description(description) {
        }

        template<typename T>
        GuiOption<T> *asOptionType() {
            return dynamic_cast<GuiOption<T> *>(this);
        }

        [[nodiscard]] QString displayName() const {
            return this->m_displayName();
        }

        [[nodiscard]] QString description() const {
            return this->m_description();
        }

        virtual QWidget *getWidget(QWidget *parent = nullptr) = 0;

    protected:
        const std::function<QString()> m_displayName;
        const std::function<QString()> m_description;
    };

    template<typename T>
    class GuiOption : public IGuiOption {
    public:
        GuiOption(
            const std::function<QString()> &name,
            const std::function<QString()> &description,
            std::function<T()> getter,
            std::function<void(T)> setter
        ) : IGuiOption(name, description),
            m_getter(std::move(getter)),
            m_setter(std::move(setter)) {
        }

        T operator()() {
            return this->get();
        }

        void operator()(T value) {
            this->set(value);
        }

        T get() {
            return this->m_getter();
        }

        void set(T value) {
            this->m_setter(value);
        }

    private:
        const std::function<T()> m_getter;
        const std::function<void(T)> m_setter;
    };

    template<typename T>
    class GuiOptionWithPresets : public GuiOption<T> {
    public:
        GuiOptionWithPresets(
            const std::function<QString()> &name,
            const std::function<QString()> &description,
            std::function<std::filesystem::path()> getter,
            std::function<void(std::filesystem::path)> setter,
            const std::initializer_list<std::filesystem::path> &presets
        ) : GuiOption<std::filesystem::path>(
                name,
                description,
                std::move(getter),
                std::move(setter)
            ),
            m_presets(presets) {
        }

        const std::vector<T> &presets() const {
            return this->m_presets;
        }

    protected:
        const std::vector<T> m_presets;
    };
}

#endif // LODESTONE_GUIOPTION_H
