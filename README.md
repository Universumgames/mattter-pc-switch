# Matter PC Switch

Turn on a desktop PC from any Matter-compatible smart home app, and see whether it is running.

An ESP32-H2 sits next to the PC's front-panel header. One relay is wired in parallel with the power button and "presses" it, while a second one follows the power LED and reports the PC's state back. The device communicates via **Matter over Thread** and shows up as an on/off light.

## Behaviour

| Event | Result |
| --- | --- |
| Switched **on** in the app, PC is off | Power button is pressed for 100 ms |
| Switched **on** in the app, PC is already on | Ignored |
| Switched **on** within 5 s of the last state change | Ignored, to prevent rapid toggling |
| Switched **off** in the app | Nothing happens; remote shutdown is deliberately disabled |
| PC is turned on or off by any other means | State in the app is updated after about 1 s |

The physical power button keeps working as usual.

## Hardware

- ESP32-H2-DevKitM-1
- 2 relays (5 V coil)
- 2 NPN transistors, each with a 150 Ω base resistor
- A Thread border router and a Matter controller on your network (e.g. a HomePod, Apple TV 4K or Google Nest Hub with Thread support)

### Wiring

| Function | GPIO | Connection |
| --- | --- | --- |
| Power button (output, active high) | 2 | GPIO → 150 Ω → transistor base. The transistor switches the coil of relay 1, whose contact is in parallel with the PC's power button. |
| PC status (input, active low) | 22 | Contact of relay 2 to GND, using the internal pull-up. The coil is fed from the PC's 5 V and switched by a transistor driven from the power LED signal via 150 Ω. |

On the PC this was built for, the LED signal measures about 0.6 V when off and 5 V when on. Check yours before connecting anything.

> [!NOTE]
> If you use bare relays rather than modules, add a flyback diode across each coil.

Circuit files:

- [`Circuit.fzz`](Circuit.fzz): Fritzing perfboard layout
- [`PC_status_circuit.asc`](PC_status_circuit.asc): LTspice simulation of an alternative status input using a PC817C optocoupler

### Case

[`case/`](case) contains a 3D-printable case with an open top and cutouts for USB-C and the header cables. Print `case.stl` or `case.3mf` directly, or adjust the dimensions in `parameters.scad` and re-export `case.scad` with OpenSCAD.

## Getting started

You need [PlatformIO](https://platformio.org/), plus Python 3 with `virtualenv`, `esptool` and the Cairo library for the pairing code.

1. **Set the serial port.** It is hard-coded as `/dev/cu.usbmodem21401` in both `platformio.ini` (`upload_port`) and `Makefile` (`upload_nvs`).

2. **Choose your pairing credentials.** Change the passcode (`-p`) and discriminator (`-d`) in `dev_tools/Makefile`, then generate the factory data:

   ```sh
   make generate_nvs
   ```

   This creates `factory_partition.bin`, `matter_qr.png` and `onboarding_codes.csv` in `dev_tools/out/`.

3. **Build and flash the firmware, then the factory data:**

   ```sh
   pio run -e esp32h2 -t upload
   make upload_nvs
   ```

   `make upload_nvs` overwrites the whole NVS partition, **including existing pairings**. It is only needed for the first setup or to change credentials, not for firmware updates.

4. **Pair the device.** Scan `dev_tools/out/matter_qr.png` with your smart home app, or enter the code from `onboarding_codes.csv`. The app may warn that the device is uncertified, as it uses Matter test vendor IDs.

To view the logs, run `pio device monitor`.

## Configuration

Run `pio run -e esp32h2 -t menuconfig` and open **PC Matter Switch Configuration**:

| Option | Value in `sdkconfig.esp32h2` | Description |
| --- | --- | --- |
| `RELAY_PIN` | 2 | Output to the power button relay |
| `PC_STATUS_PIN` | 22 | PC status input |
| `PC_SWITCH_DURATION_ON` | 100 ms | Press duration (currently has no effect, see below) |
| `PC_SWITCH_DURATION_TIMEOUT` | 5000 ms | Lockout after a state change, in whole seconds |

If `sdkconfig.esp32h2` is regenerated, the pins fall back to the Kconfig defaults (relay 5, status 4).

## Project structure

```text
main/                 Entry point and Kconfig options
lib/PC_Controller/    PC logic: power button, status input, lockout
lib/MatterHelper/     Reusable wrapper around esp-matter (node, relay, trigger)
components/           Device HAL for the supported ESP32 boards
dev_tools/            Factory data and Matter QR code generator
case/                 3D-printable case (OpenSCAD)
```

To add another endpoint, derive from `MatterComponent` and register it with `MatterManager` in `main/app_main.cpp`.

## Known limitations

- After switching **off** in the app, it shows "off" even though the PC is still running, until the PC's state next changes.
- `PC_SWITCH_DURATION_ON` is ignored; the press duration is fixed at 100 ms in `Matter_Trigger.cpp`.
- Only the ESP32-H2 is set up as a build target. The HAL and `sdkconfig.defaults.*` files for other chips are untested here.
- Matter test credentials are used, so this is meant for personal use, not for production.
