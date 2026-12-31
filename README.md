# Qiachip Wi-Fi + RF ceiling fan module on ESPHome

A ready config and a short how-to for running a Qiachip (Tuya) ceiling fan and light module on
[ESPHome](https://esphome.io). Local control from Home Assistant, no cloud, no soldering.

**This is for the Wi-Fi + RF version** (FLCW-110V / FLCW-220V). It has Wi-Fi inside, and it comes
with an RF remote. If yours has only one of the two, this guide is not for it. Qiachip's RF-only
kits (FLC-110V / FLC-220V and FLC05) look almost the same.

<p align="center">
  <img src="images/kit.jpg" width="48%" alt="The kit: a brown Qiachip box marked Wifi Version, the white remote, its wall holder and the black module">
  <img src="images/module-and-remote.jpg" width="48%" alt="The black module, marked Fan lamp controller, next to the white remote">
</p>
<p align="center"><sub>Photos: Qiachip</sub></p>

> [!WARNING]
> The module is wired to mains voltage. Turn off the breaker before you touch any wire.
> A failed flash can leave the module dead, and I know of no way back to the Tuya firmware.
> You do this at your own risk.

## What you get

- Fan on, off and three speeds. It always starts on low.
- Light on and off. The module cannot dim.
- The RF remote keeps working, and Home Assistant sees what it did.
- After a power cut, the light comes on and the fan stays off. A Wi-Fi drop changes nothing.
- Not included: the sleep timer.

All four of my modules have been running ESPHome since June 2026.

## How to flash it

You need a Linux computer (not a virtual machine) close to the module. The tool takes over its
Wi-Fi, so use a network cable for the internet.

**Do not update the module in the SmartLife app first.** Newer Tuya firmware can block this
method. Mine had version 2.0.2, on a CB2S chip (BK7231N).

1. Get the flashing tool, and add the network fix from this project. Without the fix, one of my
   modules never got an address.

   ```bash
   git clone https://github.com/binyae/qiachip-ceiling-fan-esphome
   git clone https://github.com/tuya-cloudcutter/tuya-cloudcutter
   cd tuya-cloudcutter
   git apply ../qiachip-ceiling-fan-esphome/dhcp-broadcast.patch
   sudo ./install-requirements.sh
   ```

2. Start it. Put the name of your Wi-Fi adapter in place of `wlan0` (`iw dev` shows it).

   ```bash
   sudo ./tuya-cloudcutter.sh -v -w wlan0 -t 300 \
     -p qiachip-flc-220vflc-110v-light-and-fan-controller \
     -f ESPHome-kickstart-bk7231n-tuya-2026-10-06.ota.ug.bin
   ```

   The name says `flc`, but it is the right one for the FLCW too. If the last file is missing,
   `ls custom-firmware | grep kickstart-bk7231n` shows its new name.

3. When the tool asks, switch the module's power off and on three times, one second each
   (some need four or five). It blinks fast. Do it again, and it blinks **slowly**, which is what
   you need. The tool asks for this **twice**.

4. It worked when you see a Wi-Fi network named `kickstart-bk7231n`, whatever the tool's last
   message says. Join it with your phone (no password), open `http://192.168.4.1` and enter your
   home Wi-Fi.

5. In this project's folder, copy `secrets.yaml.example` to `secrets.yaml` and fill it in. Change
   the two names at the top of `ceiling-fan.yaml`. Then install it with
   [ESPHome 2026.10 or newer](https://esphome.io/guides/installing_esphome/). Your router shows the
   module's IP address.

   ```bash
   esphome run ceiling-fan.yaml --device 192.168.0.50
   ```

6. Delete the `allow_plaintext_upload` line from `ceiling-fan.yaml`. Add the module in Home
   Assistant, by its IP address if it does not show up. It asks for the key from `secrets.yaml`.

## If it gets stuck

- **The tool never finds the module:** it must blink slowly, not fast. Repeat step 3 while the
  tool scans, and move the computer closer.
- **The log goes quiet after `DHCPACK`:** two of my four stopped here. A push from the SmartLife
  app got both going, see the tool's
  [FAQ](https://github.com/tuya-cloudcutter/tuya-cloudcutter/wiki/FAQ#my-device-gets-stuck-after-dhcp-what-can-i-do).
  Give the app only the `cloudcutterflash` network. With your home Wi-Fi, it can update the module.
- **Step 5 stops halfway:** the Wi-Fi is weak. Try again, nothing is lost.

If you try it, please open an issue and tell me how it went.

## Credits and license

Flashing: [tuya-cloudcutter](https://github.com/tuya-cloudcutter/tuya-cloudcutter). Starter
firmware and chip support: [ESPHome-Kickstart](https://github.com/libretiny-eu/esphome-kickstart)
and [LibreTiny](https://github.com/libretiny-eu/libretiny). This project is not connected to
Qiachip, Tuya or ESPHome.

[MIT](LICENSE), except the two photos, which come from
[Qiachip's shop page](https://qiachip.com/products/qiachip-universal-ceiling-fan-and-lights-wireless-remote-control-kit-with-wifi).
The patch changes tuya-cloudcutter, also MIT, © 2022 Khaled Nassar, Tom Clement and Jilles Groenendijk.
