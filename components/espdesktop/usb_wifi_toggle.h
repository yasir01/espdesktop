#pragma once

// The Wi-Fi setup and Setup screens offer a Wi-Fi on/off button only while the
// paired desktop app is connected over USB and no Wi-Fi network is saved. The
// button changes the same saved setting as the app's Use USB / Use Network
// option, so the choice survives a restart. Builds without the setup hotspot
// (deployed OTA builds) have nothing to switch back to and omit the button.

#include <functional>

#include "esphome/core/defines.h"

#if defined(USE_COMPANION_USB) && defined(USE_WIFI) && defined(USE_WIFI_AP)
#define ESPDESKTOP_USB_WIFI_TOGGLE 1
#include "esphome/components/wifi/wifi_component.h"

namespace esphome::companion {
// Defined by the Companion component. Declared here to keep this globally
// included header free of the Companion server headers.
bool companion_usb_session_active();
bool companion_request_usb_wifi(bool enabled);
}  // namespace esphome::companion
#endif

struct UsbWifiToggleUi {
  bool initialized = false;
  // Set when the button text must be rebuilt, for example after a language change.
  bool dirty = true;
  bool visible = false;
  bool wifi_enabled = true;
  // Registered by the WiFi setup screen, which owns the refresh script. The
  // Setup screen is shared with Ethernet builds and cannot name that script.
  std::function<void()> refresh_soon;
};

inline UsbWifiToggleUi &usb_wifi_toggle_ui() {
  static UsbWifiToggleUi ui;
  return ui;
}

inline void usb_wifi_toggle_mark_dirty() { usb_wifi_toggle_ui().dirty = true; }

inline bool usb_wifi_toggle_wifi_enabled() {
#ifdef ESPDESKTOP_USB_WIFI_TOGGLE
  auto *wifi = esphome::wifi::global_wifi_component;
  return wifi != nullptr && !wifi->is_disabled();
#else
  return true;
#endif
}

inline bool usb_wifi_toggle_available() {
#ifdef ESPDESKTOP_USB_WIFI_TOGGLE
  auto *wifi = esphome::wifi::global_wifi_component;
  return wifi != nullptr && !wifi->has_sta() && esphome::companion::companion_usb_session_active();
#else
  return false;
#endif
}

// Queue the opposite of the current Wi-Fi state. The Companion loop saves and
// applies it; the setup screens pick up the change on their next refresh.
inline bool usb_wifi_toggle_press() {
#ifdef ESPDESKTOP_USB_WIFI_TOGGLE
  if (!usb_wifi_toggle_available()) return false;
  if (!esphome::companion::companion_request_usb_wifi(!usb_wifi_toggle_wifi_enabled())) return false;
  if (const auto &refresh = usb_wifi_toggle_ui().refresh_soon) refresh();
  return true;
#else
  return false;
#endif
}
