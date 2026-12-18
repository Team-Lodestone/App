//
// Created by zero on 12/17/26.
//

#ifndef LODESTONE_NBTEDITORSCREEN_H
#define LODESTONE_NBTEDITORSCREEN_H
#include "Lodestone.App/gui/screen/Screen.h"

#include <QWidget>
#include <QVBoxLayout>

class QWidget;

namespace lodestone::app {
    class LodestoneApp;
}

namespace lodestone::app::gui::screen::screens {
    class NbtEditorScreen : public Screen {
        Q_OBJECT
    public:
        explicit NbtEditorScreen(LodestoneApp *app, QWidget *parent = nullptr);

        QString getTitle() override;
    private:
        QString m_title;
        QVBoxLayout *m_layout;
    };
}

#endif //LODESTONE_NBTEDITORSCREEN_H
