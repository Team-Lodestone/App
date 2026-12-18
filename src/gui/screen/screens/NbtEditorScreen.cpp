//
// Created by zero on 12/17/26.
//

#include "Lodestone.App/gui/screen/screens/NbtEditorScreen.h"

#include "Lodestone.App/gui/widgets/DragAndDropWidget.h"

lodestone::app::gui::screen::screens::NbtEditorScreen::NbtEditorScreen(LodestoneApp *app, QWidget *parent) : Screen(app, parent) {
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // LAYOUT INIT
    this->m_layout = new QVBoxLayout();
    // this->m_layout->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    this->m_layout->setSpacing(10);

    //CHILDREN INIT
    const auto container = new widgets::DragAndDropWidget();
    container->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    container->setAttribute(Qt::WA_StyledBackground, true);
    container->setStyleSheet("border: 2px dashed #666;");
    container->setObjectName("NBTDropContainer");
    this->m_layout->addWidget(container);

    this->setLayout(this->m_layout);
}

QString lodestone::app::gui::screen::screens::NbtEditorScreen::getTitle() {
    return tr("NBT Editor");
}
