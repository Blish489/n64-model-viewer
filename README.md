# N64 Model Viewer

A small Nintendo 64 homebrew model viewer. The target controls and scene are:

- Black background.
- Flat, untextured gray models with simple directional lighting.
- Flat fake-shadow patches (not real-time shadow mapping).
- Models rotate continuously.
- **START/SELECT cycle:** model 1 → model 2 → both → model 1.
- An in-game FPS counter.

## Models

Put the two Prisma3D OBJ exports in the repository as:

- `incoming/model1.obj` — first model (expected: 372 vertices, 124 faces).
- `incoming/model2.obj` — second model (expected: 954 vertices, 318 faces).

Then normalize them (decimal commas in the exports are converted to decimal points; material-library references are removed because the scene uses one flat gray material):

```sh
python3 tools/prepare_obj.py incoming/model1.obj models/model1.obj
python3 tools/prepare_obj.py incoming/model2.obj models/model2.obj
```

The converter preserves OBJ geometry and face indices. It does not invent or simplify geometry.

## Build status

The repository is being prepared for a libdragon **preview** build because the preview branch provides 3D options (OpenGL 1.1 and Tiny3D). Preview APIs can change, so the build configuration and renderer still need to be pinned and tested together. No ROM is claimed to exist until a successful build artifact is produced.

The two source OBJ files have now been added under `incoming/`, and normalized copies are committed under `models/`. The conversion preserved the geometry counts (model 1: 372 vertices / 124 faces; model 2: 954 vertices / 318 faces), converted decimal commas to decimal points, and removed material-library directives. The validation workflow is configured to run on model changes and upload normalized OBJ files as an artifact. It is not yet a ROM build workflow.

## Emulator note

The FPS counter in the program will measure the application's own frame loop. M64Plus FZ may also show a separate emulator performance/FPS overlay; those are different measurements.
