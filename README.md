# OpenRGB AULA WIN68 Plugin    **[نسخهٔ فارسی](README-Persian.md)**

![Project Logo](assets/Logo.png)

Connect your **AULA WIN68 HE** to **OpenRGB** and sync its lighting with your other RGB devices. The Windows x64 build targets OpenRGB 1.0.

## Features

- Built-in lighting effects with brightness and speed controls.

- **Direct** mode for per-key control and OpenRGBEffectsPlugin.

- Named keys and a keyboard layout in **Toggle LED View**.

- Automatic USB reconnection without restarting OpenRGB or rescanning devices.

- Reads the active built-in effect and its settings from the keyboard at startup and after reconnecting.

- Updates **Devices** when Fn shortcuts change the effect, brightness, or speed, without sending periodic lighting requests.

- Keeps the brightness setting when lighting is toggled with **Fn+Space**.

> [!NOTE]
> Very fast per-key updates can cause missed or stuck keystrokes on this keyboard. If this happens while typing or gaming, switch to a built-in effect.

## Demo video

[![Watch the demo video](https://img.youtube.com/vi/DybYsERCELA/maxresdefault.jpg)](https://youtu.be/DybYsERCELA)

## Installation

1. Download the Windows x64 ZIP from [Releases](https://github.com/BARDIA156/OpenRGB-WIN68/releases) and extract it.

2. Close OpenRGB and copy `OpenRGB-WIN68.dll` into the OpenRGB `plugins` folder (usually `C:\Program Files\OpenRGB\plugins`). Replace the previous plugin DLL if you are upgrading.

3. Start OpenRGB and select **AULA WIN 68 HE** in **Devices**.

If you find a bug, please report it in [Issues](https://github.com/BARDIA156/OpenRGB-WIN68/issues).

The plugin uses `hidapi-hotplug.dll` from the OpenRGB installation. If an older plugin ZIP left a duplicate in `plugins`, only that duplicate can be removed; keep the copy beside `OpenRGB.exe`.

## Building from source

1. Fork this repository and enable workflows in **Actions** if prompted.

2. Select **Build AULA WIN68 HE plugin** and click **Run workflow**.

3. Download the ZIP from **Artifacts** after the build succeeds. The name follows `OpenRGB-WIN68-v<version>-x64`.

The workflow lives at `.github/workflows/build-plugin.yml` and builds against OpenRGB's `release_1.0` branch using Qt 6.8.3 and MSVC 2022.

## Credits

Thanks to **MrWhosNexus** for [Aether-HE](https://github.com/MrWhosNexus/Aether-HE) and the protocol research that helped make this plugin possible.

---

Made with ❤️ and 🍵 by **BARDIA156**
