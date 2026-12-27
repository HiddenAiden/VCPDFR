<div align="center">

<img src="assets/vcpdfr-logo.png" alt="VCPDFR" width="640" />

### Vice City Police Department: First Response

**Put on the badge. Work the streets of Leonida.**

A law enforcement modification for **Grand Theft Auto VI**.

<br />

![Status](https://img.shields.io/badge/status-in%20development-ff9a5a?style=for-the-badge)
![Platform](https://img.shields.io/badge/platform-Windows%20x64-ff5fa2?style=for-the-badge)
![Game](https://img.shields.io/badge/game-GTA%20VI-b35cff?style=for-the-badge)

</div>

---

## What is VCPDFR?

**VCPDFR** aims to turn Grand Theft Auto VI into a police simulator. Go on duty as an officer in Vice City and the rest of Leonida, patrol the streets, respond to calls, chase suspects, and make arrests.

If you played **LCPDFR** for GTA IV or **LSPDFR** for GTA V, you already know the idea.

> **Early prototype:** the current development branch implements duty/callout state and a minimal ViceHook menu. It is not yet a playable police simulator.

## Planned features

- Clock in at police stations and choose a department, rank and patrol vehicle.
- Receive location-based dispatch callouts and respond with lights and sirens.
- Conduct traffic stops, run plates and IDs, issue warnings or tickets.
- Pursue suspects on foot and in vehicles.
- Cuff, transport and book suspects.
- Request backup and specialist services.
- Extend the mod through a plugin API, custom callouts, vehicles and liveries.

## Roadmap

| Phase | Goal | Status |
| :---: | :--- | :---: |
| 1 | Core framework: going on duty, patrol, basic dispatch | 🟠 Prototype |
| 2 | Traffic stops, pursuits, arrests | ⚪ Not started |
| 3 | Callout system and starter callouts | ⚪ Not started |
| 4 | Backup, services, and the police computer | ⚪ Not started |
| 5 | Plugin API and modding docs | ⚪ Not started |
| 6 | Public release | ⚪ Not started |

## Current technical direction

The first native integration targets the community modding chain for GTA VI Xbox Series build **1.0.2.1**:

- **Vodka Continued** runs the game files on Windows;
- **ViceHook** loads the native `.asi` plugin and provides its SDK;
- **VISE** is a separate compatible mod loader and is not required by the current prototype.

These are community tools, not an official Rockstar PC SDK. Native functions must be checked individually because their names and behaviour have different verification levels.

The game-independent core and its tests can be built without GTA VI. See [docs/development.md](docs/development.md) for build instructions, current limitations and references.

## Installation

No end-user release is available yet. Developers can build the prototype from the `feat/core-framework` branch using the instructions in [docs/development.md](docs/development.md).

## Contributing

Ideas, feedback and help are welcome. Open an issue, fork the repository and submit a pull request. Vehicle modelers, livery artists and callout writers are especially welcome.

## Disclaimer

VCPDFR is a **fan-made modification**. It is not affiliated with, endorsed by, or connected to Rockstar Games or Take-Two Interactive. *Grand Theft Auto* and *GTA* are trademarks of Take-Two Interactive Software, Inc.

Use only game files you are legally entitled to use. VCPDFR is intended for **single-player only**.

<div align="center">

**Stay safe out there, officer.**

</div>
