# N64 Model Viewer

A small Nintendo 64 homebrew model viewer built with libdragon Preview's OpenGL 1.1 implementation.

## Implemented scene and controls

- Black background.
- Two imported Prisma3D models, flat gray and untextured.
- Directional lighting with ambient fill.
- Simple flat oval shadow patches (not dynamic shadow mapping).
- Continuous rotation around the vertical Y axis.
- Three display modes in order: model 1 → model 2 → both → model 1.
- An in-game FPS counter measured from the application's own frame loop.

**Controls:** press **START** or **L** to cycle modes. The original N64 controller has no dedicated SELECT button, so these are the available in-game cycle inputs. If using a virtual controller, map one of its buttons to L or Start.

## Model assets

Source OBJ files are in `incoming/`; normalized copies are in `models/`.

| Model | Vertices | Triangles |
|---|---:|---:|
| Model 1 | 372 | 124 |
| Model 2 | 954 | 318 |

The OBJ-to-C build tool triangulates faces, centers and scales each model to a common display size, and generates triangle vertex/normal arrays. Geometry is retained; no texture or material file is needed.

## Build

The project uses the libdragon **preview** SDK because that branch includes OpenGL 1.1 for N64. Preview APIs can change, so the build image is tagged `preview`.

The GitHub Actions workflow `.github/workflows/build-rom.yml` builds `n64-model-viewer.z64` and uploads it as an artifact named `n64-model-viewer-z64`. Check the repository's **Actions** tab for the result. A ROM is only considered ready after that workflow succeeds; no successful ROM build has yet been confirmed.

## FPS note

The on-screen counter measures the program's own frame loop. M64Plus FZ's optional performance overlay is a separate emulator-side measurement.
