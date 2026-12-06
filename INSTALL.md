# Install the EspDesktop fork build

> **Unofficial fork build.** This guide covers the builds published by [yasir01/espdesktop](https://github.com/yasir01/espdesktop), a fork of [jtenniswood/espdesktop](https://github.com/jtenniswood/espdesktop). They are not official EspDesktop releases. For the official firmware and apps, follow the guides at [espdesktop.com](https://espdesktop.com/).

## What the fork build adds

- **Wi-Fi toggle on the touchscreen ([#1](https://github.com/yasir01/espdesktop/pull/1)):** if the display has **no saved Wi-Fi** and the EspDesktop app is connected **over USB**, the setup screens show a **WiFi On / WiFi Off** button. Turning Wi-Fi off also stops the setup hotspot, and the display remembers the choice after a restart.
- **USB pairing on Windows:** the fork's Windows app asks the display to show its pairing code over USB. The released Windows app 1.6.5 doesn't, so a display without Wi-Fi never shows a code with it.
- **Everything else** from upstream `main` after v1.6.5.

## Downloads

| File | What it's for |
|---|---|
| `espdesktop-4848s040-wifi-toggle.factory.bin` | Firmware for the **Guition ESP32-S3 4848S040** (4-inch square) display |
| `EspDesktop-Windows-1.6.5-fork.1-x64-Setup.exe` | Windows app for Intel and AMD PCs |
| `EspDesktop-Windows-1.6.5-fork.1-arm64-Setup.exe` | Windows app for Windows on Arm PCs |
| `EspDesktop-Mac-fork.1.dmg` | Mac app for Apple silicon Macs (M1 or newer), macOS 13 or newer |
| `SHA256SUMS.txt` | Checksums for checking the downloads |

Download them from **Assets** at the bottom of the [v1.6.5-fork.1 release page](https://github.com/yasir01/espdesktop/releases/tag/v1.6.5-fork.1). Newer fork builds, if any, are listed on the [fork's releases page](https://github.com/yasir01/espdesktop/releases).

---

## Step 1: Install the firmware on the display

You need:
- A **USB-C data cable.** Some cables only charge; if no port appears, try another cable.
- **Chrome or Edge** on a Windows PC or Mac.

**Before you start:**
- Quit the EspDesktop app, because only one program can use the display's USB port at a time.
- **Installing the `.factory.bin` erases the display's saved settings:** Wi-Fi, pairing, cards and layout. The file covers the whole start of the display's memory, including where settings are stored. If the display is already set up and on Wi-Fi, [save a backup](https://espdesktop.com/settings/backup#export-a-backup) first, then pair again afterwards.

### Install from the browser (Windows and Mac)

1. Download `espdesktop-4848s040-wifi-toggle.factory.bin`.
2. Plug the display into your computer with the USB-C cable.
3. In Chrome or Edge, open **https://web.esphome.io** and select **Connect**.
4. Pick the display's port:
   - **Windows:** usually **USB-SERIAL CH340 (COM3)**. The COM number may differ.
   - **Mac:** usually **USB Serial** or a name with `usbserial` or `wchusbserial`.
5. Select **Install** and choose the `.factory.bin` file you downloaded. Confirm **Install**.
6. Wait until it shows the install is complete, about 1 to 2 minutes. Leave the cable plugged in while the display restarts.

**If no port appears:**
- Try another USB-C cable or USB port.
- **Windows:** open **Device Manager → Ports (COM & LPT)**. If the display shows as an unknown device, install the CH340 driver from WCH, the chip maker: [wch-ic.com](https://www.wch-ic.com/downloads/CH341SER_EXE.html).
- **Mac:** recent macOS versions include the CH340 driver. On older versions, install the macOS driver from [wch-ic.com](https://www.wch-ic.com/downloads/CH34XSER_MAC_ZIP.html).

### Install from the command line (optional, for advanced users)

With Python installed, run `pip install esptool`. Then, with the app closed:

```
# Windows (use your COM port)
esptool --chip esp32s3 --port COM3 write-flash 0x0 espdesktop-4848s040-wifi-toggle.factory.bin

# Mac (find the port with: ls /dev/cu.*)
esptool --chip esp32s3 --port /dev/cu.usbserial-XXXX write-flash 0x0 espdesktop-4848s040-wifi-toggle.factory.bin
```

### Keep this firmware

Official firmware updates replace this build and remove the Wi-Fi toggle. If the display is on Wi-Fi, open its settings and turn off **System → Firmware → Firmware updates → Auto updates**. A display without Wi-Fi can't download updates.

---

## Step 2a: Install the app on Windows

1. Download the setup file for your PC:
   - **x64** for Intel or AMD PCs (most PCs).
   - **arm64** for Windows on Arm.
   - If unsure, check **Settings → System → About → System type**.
2. If EspDesktop is already running, right-click its tray icon (by the clock) and choose **Exit**.
3. Run the setup file. The installer isn't signed, so Windows SmartScreen may show "Windows protected your PC". Select **More info → Run anyway**.
4. It installs for your user only, with no administrator access needed. It upgrades an existing EspDesktop install and **keeps your pairing**.
5. Open **EspDesktop** from Start.

This build reports version 1.6.5, so it won't offer the official 1.6.5 as an update. A later official release (1.6.6 or newer) will be offered as normal.

## Step 2b: Install the app on Mac

1. Download `EspDesktop-Mac-fork.1.dmg` and open it.
2. Drag **EspDesktop** into **Applications**. If an older EspDesktop is open, quit it first and choose **Replace**.
3. The app isn't signed by Apple, so the first time macOS will say it can't verify the developer:
   1. Open **EspDesktop** from Applications and choose **Done** when the warning appears.
   2. Open **System Settings → Privacy & Security**, scroll down, and select **Open Anyway** next to EspDesktop.
   3. Enter your Mac password if asked, then choose **Open**.
4. Give it the permissions it asks for, such as Accessibility and Automation. These let the display control your Mac.

This build shows version **1.0.0**, because fork builds don't carry release version numbers. The Mac app may offer the official 1.6.5 as an update. Taking it is fine, since the official Mac app already pairs over USB.

---

## Step 3: Connect the display over USB

1. Plug the display into the computer with the USB-C data cable.
2. In EspDesktop:
   - **Windows:** open **Display**, choose **Connect by USB**, select the display's **COM** port, and choose **Continue**.
   - **Mac:** choose **Add device**, select **Connect by USB** for the display's port, and choose **Continue**.
3. Enter the **4 letters** shown on the touchscreen.
   - If the display was paired before, confirm **Reset pairing** on the touchscreen to get a new code.
   - If no code appears, choose **Show on display** in the app.

## Step 4: Use the Wi-Fi toggle

The button appears only when **both** of these are true:
- The display has **no saved Wi-Fi network**. A fresh install from the `.factory.bin` has none. If Wi-Fi was set up later, use **System → Factory Reset → Complete reset** in its settings. This also clears cards and pairing, so save a backup first.
- EspDesktop is **connected over USB**.

Then:
1. On the **Configure your WiFi** screen, tap the blue **WiFi On** button. Wi-Fi and the hotspot turn off, the button reads **WiFi Off**, and the display moves to the **Setup** screen.
2. The setting is kept after a restart.
3. Tap **WiFi Off** to turn Wi-Fi back on and show the hotspot instructions again.
4. Unplug USB or quit the app, and the button disappears.

---

## Testing status

- **Firmware:** compiled and checked by GitHub Actions (CI, Firmware Compile). On a real 4848S040, the Wi-Fi toggle, its restart behaviour and USB pairing were tested with the Windows app.
- **Windows app:** built, installed, opened, upgraded and uninstalled automatically on x64 and Arm by GitHub Actions. USB pairing works with the same source code.
- **Mac app:** built and checked by GitHub Actions (tests, bundle and entitlements). **Not yet tested with a display.**
- Other displays (ESP32-P4 boards) are **not** included or tested in this release.

## Check a download (optional)

Compare the result with `SHA256SUMS.txt`:
- **Windows (PowerShell):** `Get-FileHash .\FILE_NAME -Algorithm SHA256`
- **Mac (Terminal):** `shasum -a 256 FILE_NAME`
