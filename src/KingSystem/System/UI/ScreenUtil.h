#pragma once

namespace ksys::ui {

/// Shows or hides the icon that indicates that data is being loaded.
void showLoadIcon(bool show);
/// Shows or hides the icon that indicates that data is being saved.
void showSaveIcon(bool show);
bool isFadeScreenOpen();
/// Asks the player to change the controller style. This is only done a few times.
void warnJoyConWirelessStyle();

}  // namespace ksys::ui
