# Classic Multi (WLED 16 usermod)

Old-fashioned multi-colour Christmas string: repeating red, green, blue, orange and
yellow bulbs. Works on any ESP32 board, any strip length, any number of outputs.

## Effect: Classic Multi

| Control        | What it does |
|----------------|--------------|
| Speed          | Chase speed and twinkle speed |
| Twinkle depth  | How far bulbs dim when Twinkle is on |
| Bulb size      | Lit pixels per bulb (1-10) |
| Gap            | Dark pixels between bulbs (0-10). Gap colour = colour slot 2 |
| Color shift    | 0 = colours stay put; higher = each bulb slowly fades to the next colour |
| Use palette    | Off: built-in classic colours. On: 5 colours sampled from the selected palette |
| Chase          | Moves the whole string along, one pixel at a time |
| Twinkle        | Gentle incandescent-style flicker per bulb |

Being a 1D effect, on a 2D matrix it is expanded like any other 1D WLED effect.

## Palettes (built in)

* Classic: C9 Multi — hard-edged red / green / blue / orange / yellow
* Classic: C9 Blend — the same colours, smoothly blended
* Classic: Vintage Multi — deep red, emerald, cobalt, amber, pink, warm white

## Palettes without reflashing

`palettes/palette0.json`, `palette1.json`, `palette2.json` are the same three palettes
as WLED custom palettes. Upload them to any board running stock WLED 0.14+
(`http://<wled-ip>/edit`, upload) and they appear as custom palettes.
Uploading overwrites any custom palette with the same file name.
