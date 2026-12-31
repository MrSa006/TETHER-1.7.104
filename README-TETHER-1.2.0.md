# TETHER 1.2.0 AE - Side by Side
### Skyrim Special Edition / Anniversary Edition runtime 1.7.104.0 only

An optional update for the existing TETHER 1.1.0 AE port. Both the original Lead by Hand behavior and the new experimental Walk Side by Side mode are available in a single DLL. Each mode has separate saved movement and grip settings. The update includes the eight corrected OAR conditions so the original pulled-role animations do not play in Side by Side mode.

## Requirements
- Skyrim runtime 1.7.104.0, matching SKSE and Address Library.
- Existing TETHER 1.1.0 AE port (including its original animations), and Open Animation Replacer compatible with your runtime.
- SKSE Menu Framework for in-game settings; SkyPrompt is optional if direct hotkey operation is selected.

## Installation
Exit Skyrim. Keep the base TETHER install and any existing OAR Priority Fix installed. Install this ZIP as a separate mod with Vortex or MO2, ensuring it wins conflicts against both the base and Priority Fix. Do not install the old Side by Side test builds together with this version. Deploy and start Skyrim normally via SKSE. There are no ESPs, scripts, HKX files, or user INIs in this update.

## How to use
Open SKSE Menu Framework > TETHER > General > Hold mode, then select Lead by Hand or Walk Side by Side. Release a held hand before changing modes. Aim at an adult follower and use the configured hold key (H by default). If SkyPrompt is absent, disable Show 'Hold hands' prompt in the menu or set bShowPrompt=false under [General] in your existing TETHER.ini. Use the same hold key to release.
The settings pane changes to the selected mode's profile. Presets > Reset ... profile restores defaults for that mode without resetting the other mode or global hotkeys. Existing custom Lead by Hand settings are preserved unless reset.

Side by Side default settings:
- Left spacing -45; forward 10; follow radius 5; catch-up radius 60.
- Near player speed 0.75; far 0.35; follower speed 1.30.
- Palm offset 3; finger curl 0.65; palm alignment 0; automatic palm contact enabled; depth 0.36; thickness 0.05.
Lead by Hand default offsets: right 0, back -30, follow radius 30; original grip settings restored by reset.
Side by Side uses ordinary locomotion and adaptive hand contact, not custom paired animation files. Body dimensions, NPC behavior and other mods may affect grip; use a backed-up save when testing. Release before switching modes or adjusting contact values.

## Verification and rollback
In-game walk/release and mode switching were tested by the port maintainer on Skyrim 1.7.104, with TETHER's lead/side profiles checked. TETHER.log is under Documents/My Games/Skyrim Special Edition/SKSE. Other runtimes and other mod lists are not verified; do not claim 1.5.97, 1.6.x or VR compatibility.
To roll back, exit Skyrim, disable this update, redeploy, and let existing base DLL/config files win. The earlier port ignores the new INI fields.
No animation assets from the upstream mod are redistributed in this package.

## Credits and source
Original TETHER by KEI997 (legitassmotion): https://github.com/Kei-BWV997/TETHER
Skyrim 1.7.104 port and Side by Side adaptation: MrSa006.
OAR: Ersh; SDK distribution via OpenAnimationReplacer-RaySense: Smooth.
SKSE Menu Framework (LGPL-2.1 API) and SkyPrompt (A. Ege Yilmaz).
CommonLibSSE-NG: Ryan/rsm-McKenzie, powerof3 and alandtse/current contributors: https://github.com/alandtse/CommonLibSSE-NG
See included notices, licenses, and the separately supplied TETHER-1.2.0-AE-Skyrim-1.7.104-Source.zip for exact corresponding source and build instructions.
