# WASM Mouse Clock

The classic DHTML "clock that trails your mouse pointer" — but the trail physics
(easing) and all the trig positioning are compiled to **WebAssembly** (from `clock.c`).
JavaScript only creates the DOM nodes and paints positions each frame.

Original idea: siakhooi/javascript-clock-mouse-pointer.

## Build
```
clang --target=wasm32 -O2 -nostdlib -ffreestanding \
  -Wl,--no-entry -Wl,--export-all -Wl,--allow-undefined -o clock.wasm clock.c
```
`sin`/`cos` are imported from the JS host (freestanding wasm has no libm).
