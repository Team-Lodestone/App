//
// Created by zero on 12/17/26.
//

#ifndef LODESTONE_DRAGANDDROPWIDGET_H
#define LODESTONE_DRAGANDDROPWIDGET_H
#include <QDropEvent>

#include "OptionWidget.h"

namespace lodestone::app::gui::widgets {
    class DragAndDropWidget : public QWidget {
    public:
        explicit DragAndDropWidget(QWidget *parent = nullptr);

    protected:
        void dragEnterEvent(QDragEnterEvent *event) override;

        void dragMoveEvent(QDragMoveEvent *event) override;

        void dropEvent(QDropEvent *event) override;

    private:
        QVBoxLayout *m_layout;
    };
}

#endif //LODESTONE_DRAGANDDROPWIDGET_H
