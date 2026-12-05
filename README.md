# nice-view-art

A nice!view status screen for ZMK **main / v0.4 (Zephyr 4.1, LVGL 9)**, for split keyboards.

![Preview](art/preview.png)

_Left to right: central connected on Graphite; charging and pairing a new profile on NumRow; USB on Function; peripheral. Rendered from the module's drawing code with LVGL 9.3._

| Section             | Central (left)                      | Peripheral (right)      |
| ------------------- | ----------------------------------- | ----------------------- |
| Top band (24 px)    | Battery icon, connection icon       | Battery icon, link icon |
| Art (112 px)        | 68×112 image                        | 68×112 image            |
| Bottom band (24 px) | BLE profile dots, active layer name | Optional label (layer name in [dongle mode](#half-connected-to-a-dongle)) |

Connection icon: USB symbol = USB output; Bluetooth rune = connected; gear = pairing (empty profile, advertising); ✕ = paired device not connected. On the peripheral the icon shows its link to the central (rune or ✕; a dongle icon in dongle mode).

Battery: each half shows its own; the bar shows the level, a bolt replaces it while charging over USB.

Profile dots: filled = active, ring = paired, small dot = empty profile.

## Usage

`config/west.yml`:

```yaml
manifest:
  remotes:
    - name: appleboblin
      url-base: https://github.com/appleboblin
  projects:
    - name: nice-view-art
      remote: appleboblin
      revision: main
```

`build.yaml` — use `nice_view_art` instead of `nice_view`:

```yaml
include:
  - board: nice_nano//zmk
    shield: corne_left nice_view_adapter nice_view_art
  - board: nice_nano//zmk
    shield: corne_right nice_view_adapter nice_view_art
```

Requires ZMK `main` (or v0.4 once released). It will not build on v0.3 (LVGL 8).

## Options (`<keyboard>.conf`)

| Option                                   | Default |                                                                                                         |
| ---------------------------------------- | ------- | ------------------------------------------------------------------------------------------------------- |
| `CONFIG_NICE_VIEW_ART_IMAGE`             | `""`    | Path to your art `.c` file, absolute or relative to the `config/` folder. Empty = built-in placeholder. |
| `CONFIG_NICE_VIEW_ART_INVERTED`          | `n`     | Invert all colors                                                                                       |
| `CONFIG_NICE_VIEW_ART_PERIPHERAL_LABEL`  | `""`    | Text in the peripheral's bottom band, e.g. `"Corne"`                                                    |
| `CONFIG_NICE_VIEW_ART_PERIPHERAL_DONGLE` | `n`     | Peripheral connected to a dongle: dongle icon and the active layer. See below.                          |

Layer names come from each layer's `display-name` (the name in `ZMK_LAYER(name, ...)` with zmk-helpers). Layers without one show `Layer N`.

## Half connected to a dongle

When a half is a peripheral of a dongle (the dongle runs the keymap and is
wired to the computer), the normal peripheral screen shows a Bluetooth
rune, which looks the same as a half connected to a computer over
Bluetooth. With

```
CONFIG_NICE_VIEW_ART_PERIPHERAL_DONGLE=y
```

in that half's `.conf`, the peripheral screen can tell a dongle from the
other half:

| Connected to | Top right | Bottom |
| --- | --- | --- |
| a dongle | dongle icon | active layer name (same names as the central screen) |
| the other half (it sends no layer) | Bluetooth rune | `CONFIG_NICE_VIEW_ART_PERIPHERAL_LABEL` |
| nothing | ✕ | `CONFIG_NICE_VIEW_ART_PERIPHERAL_LABEL` |

The dongle icon appears once the dongle sends its first layer, a few
seconds after connecting. Until then the screen shows the Bluetooth rune.
Safe to enable on both halves of a keyboard that switches between a dongle
and a split central.

Stock ZMK never tells a peripheral which layer is active, so this needs a
layer source: the
[`zmk-dual-mode` module](https://github.com/appleboblin/zmk-dual-mode), with
`CONFIG_ZMK_DUAL_MODE_LAYER_DISPLAY=y` on the half and the layer relay on
the dongle. The option includes `<dual_mode/layer.h>` from that module, and
its Kconfig option depends on `ZMK_DUAL_MODE_LAYER_DISPLAY`, so it can't be
enabled without it.
Leave it off everywhere else; with it off nothing changes.

## Custom art

The art slot is 68 wide × 112 tall, 1-bit. Draw it upright (portrait); the converter rotates it for the panel.

```sh
pip install pillow
python3 tools/png2lvgl.py my_art.png -o config/art.c --preview preview.png
```

then in `config/corne.conf`:

```
CONFIG_NICE_VIEW_ART_IMAGE="art.c"
```

Converter flags: `--dither` (photos), `--threshold N` (0–255, default 128), `--invert` (swap ink/background in the source), `--fit contain|cover|none`. Images larger than 68×112 are shrunk; smaller ones stay pixel-exact and are centered. Dark pixels in your source image become ink; light and transparent pixels become the background. By default that is black ink on a white screen; `CONFIG_NICE_VIEW_ART_INVERTED=y` swaps them. Pixel art drawn at exactly 68×112 looks best on this panel.

The art file is compiled into both halves. Only use artwork you have the rights to.

## Credits

Drawing helpers and display setup adapted from ZMK's built-in nice!view shield (MIT). Layout idea inspired by [infely/nice-view-battery](https://github.com/infely/nice-view-battery).
