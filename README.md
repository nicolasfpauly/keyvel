# Keyvel

OP-1 original · Hundekraft 3.4 beta 25 · NFP 4.9.0 Classic · v8

Shape how each synth slot responds to your playing. Open **Shift + Synth** and choose a curve with the blue encoder. Green and white set the lower and upper limits.

<br>

<img src="images/soft.png" alt="Soft velocity curve with a range from 12 to 112 routed to amplitude" width="640">

<br>

## Send velocity to a parameter

Press orange to move between amplitude, synth and effect. Turn orange to choose a destination. The blue icon identifies the engine and the dot matches the encoder that controls the selected parameter.

<br>

<img src="images/hard.png" alt="Hard velocity curve targeting the green parameter on an effect" width="640">

<br>

Try an active effect with a clearly audible parameter. Play softly and then harder. The temporary parameter change is released when you let go of the last held key. Some engines and linked parameters cannot be targeted.

## Choke groups on classic drum kits

Tap **Shift + Drum** and release. Play a pad, then turn orange to choose **OFF** or **1–4**. Press orange to cycle. In the example below, pad 07 belongs to group 2.

<img src="images/drum.png" alt="Drum velocity page showing Soft, minimum 12, maximum 112 and pad 07 assigned to choke group 2" width="640">

Try putting an open and a closed hi-hat in the same group. Playing either pad cuts the other. Leave the kick on OFF so it rings through. Choke works even when the velocity curve is off.

Blue, green and white control the velocity curve, minimum and maximum for amplitude. Each of the eight drum slots remembers its own velocity settings and 24 pad assignments. Loading a different kit in the same slot keeps those assignments. They do not travel with an exported kit.

For classic sampled kits only. Drum+ and Sampler+ are not required. DBox and synthesised drums are outside the scope of this build. If two grouped pads start in the same audio block, the higher voice index wins.

Host previews use example settings and OG UI Rounded V5 on a 320 × 160 grid.

## Install

[keyvel.knl](dist/keyvel.knl)

This replaces the velocity page of the NFP Keyboard Area. Install only the v8 binary. The stock NFP 4.9.0 build includes v6. The choke logic has been tested on the host. Audio and gestures still need verification on hardware. The shared UI header is included for building. Expression does not have to be installed.

These are experimental builds for the original OP-1. Keep a copy of your previous plugin before replacing it. In [Qennel](https://github.com/nicolasfpauly/Qennel), apply the selected file or files, restart and check that each one is loaded. Compatibility with unmodified Hundekraft is unverified.

## Build

Use the matching SDK and Blackfin toolchain. The source in `src/` is an overlay. The script works on a temporary copy and writes the binaries to `dist/`.

```sh
export KENNEL=/path/to/ext/kennel
export TC=/path/to/blackfin-toolchain
export PYTHON=python3.14
./build.sh
shasum -a 256 -c SHA256SUMS
```

## Test the choke logic

Run `cc -Isrc tests/choke.c -o /tmp/keyvel-test && /tmp/keyvel-test` from the repository root.

## Credits

Nicolas Franck Pauly · NFP. Based on Hundekraft and pcppcp’s op1r work. Independent project for the Teenage Engineering OP-1. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
