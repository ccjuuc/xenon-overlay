# Xenon Overlay for Chromium

This is an overlay module for Chromium that adds the Xenon service and UI components.

## Structure

- `xenon_overlay/` - Main overlay directory to be placed in `chromium/src/`
  - `buildflags/` - Build configuration flags
  - `chrome/browser/` - Browser-side components
    - `xenon_manager.cc/h` - Manages the Xenon service lifecycle
    - `xenon_browser_main_extra_parts.cc/h` - Integration with Chrome's startup
    - `ui/` - UI components
      - `xenon_web_dialog.cc/h` - Frameless web dialog with CSS drag regions
      - `xenon_app_window.cc/h` - App window implementation
  - `services/` - Xenon service implementation
  - `public/mojom/` - Mojo interface definitions

## Features

### XenonWebDialog
A frameless web dialog that supports:
- `-webkit-app-region: drag` for window dragging
- `-webkit-app-region: no-drag` for interactive elements
- Custom close button
- Cross-platform support (Windows, macOS, Linux)

## Integration

1. Copy `xenon_overlay/` directory to `chromium/src/`
2. Apply patches from `patches/` directory
3. Add to `chrome/browser/BUILD.gn`:
   ```gn
   deps += [ "//xenon_overlay/chrome/browser" ]
   ```
4. Build Chrome

## Patches

Patches for modifying Chromium's original files are in the `patches/` directory.

## Build

```bash
# After integration
autoninja -C out/Debug_64 chrome
```
