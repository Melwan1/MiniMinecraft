# MiniMinecraft

## Build

If necessary, download these mackages on Ubuntu:

```bash
sudo apt install -y g++ cmake libgl-dev libglew-dev libglfw3-dev
```

Then, build the project and run it:

```bash
cmake -B build
cmake --build build
./build/main
```

## Textures

The official textures can be found at `https://mcasset.cloud/1.21.5/assets/minecraft/textures/block/`.

### Convert PNG textures to PPM

We can use `magick`:

```bash
magick <texture_name>.png -size 16x16 <texture_name>.ppm
```

### Tinting a grayscale texture

We can also use `magick`:

```bash
magick <grayscale_texture>.ppm -fill <color> -tint 100 <colored_texture>.ppm
```

The `color` attribute must have a RGB format like `"#8DB655"`.
