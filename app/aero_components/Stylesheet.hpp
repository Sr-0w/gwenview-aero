#pragma once

#include <QtWidgets>

namespace Aero {

void installStylesheet(QApplication *app) {
    app->setStyleSheet(
        "#contentContainer { background: #eef3fa; }"
        "#mainToolBar { border-image: url(:/aero_components/command_bar/background) 1 1 1 1 none stretch; border-width: 1px; }"
        "#commandButton { background: transparent; outline: none; border: none; padding: 0 15px 0 15px; }"
        "#commandButton:focus { border-image: url(:/aero_components/command_bar/button_focus) 0 3 0 3; border-width: 0 3px 0 3px; }"
        "#commandButton:hover { border-image: url(:/aero_components/command_bar/button_hover) 0 3 0 3; border-width: 0 3px 0 3px; }"
        "#commandButton:pressed { border-image: url(:/aero_components/command_bar/button_press) 0 3 0 3; border-width: 0 3px 0 3px; }"
    );
}

}