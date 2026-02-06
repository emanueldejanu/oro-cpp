# Quick Build & Run Guide

## Prerequisites Checklist

Before building, ensure you have:

- ✅ Visual Studio 2026 (or 2022) installed
- ✅ Windows SDK 10.0 (included with Visual Studio)
- ⚠️ **nlohmann/json library** (see below)

## Step 1: Download JSON Library (REQUIRED)

⚠️ **The project will NOT compile without this!**

### Option A: Download Manually
1. Visit: https://github.com/nlohmann/json/releases/latest
2. Download the file: **`json.hpp`**
3. Place it in: `cpp-port/ThirdParty/nlohmann/json.hpp`

### Option B: Download with curl (WSL/Git Bash)
```bash
cd /mnt/c/Work/Playground/oro-wpf/cpp-port
curl -L https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp \
     -o ThirdParty/nlohmann/json.hpp
```

### Option C: Download with PowerShell
```powershell
cd C:\Work\Playground\oro-wpf\cpp-port
Invoke-WebRequest -Uri "https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp" `
                  -OutFile "ThirdParty\nlohmann\json.hpp"
```

### Verify Download
The file should be at: `cpp-port/ThirdParty/nlohmann/json.hpp`
Size: ~1.1 MB (it's a header-only library)

---

## Step 2: Create Visual Studio Project

### Quick Method (Recommended)
1. **Open Visual Studio 2026**
2. **File → New → Project**
3. Search for: **"Windows Desktop Application"** (C++)
4. Click **Next**

### Configure Project
- **Project name**: `OroCpp`
- **Location**: `C:\Work\Playground\oro-wpf\cpp-port`
- **Solution name**: `OroCpp`
- ✅ Check: **Place solution and project in the same directory**
- Click **Create**

### Delete Template Files
Visual Studio creates template files we don't need. Delete:
- `framework.h`
- `targetver.h`
- `Resource.h`
- `OroCpp.cpp` (we have WinMain.cpp instead)
- `OroCpp.h`
- `OroCpp.ico` (we have app.ico from WPF project)
- `small.ico`
- `OroCpp.rc` (we'll use Resources.rc)

---

## Step 3: Add Source Files

### Create Folder Structure in Solution Explorer

Right-click **OroCpp** project → **Add → New Filter**, create:
- Main
- Windows
- Controls
- Rendering
- Geometry
- Settings
- Core
- Utils

### Add All Files

Right-click **OroCpp** project → **Add → Existing Item**, then navigate and add:

**Root:**
- Common.h

**Main folder:**
- WinMain.cpp
- Application.h
- Application.cpp
- OroCpp.manifest
- appsettings.template.json
- app.ico

**Windows folder:**
- MainWindow.h
- MainWindow.cpp

**Controls folder:**
- CornerButton.h
- CornerButton.cpp
- CornerThumb.h
- CornerThumb.cpp

**Rendering folder:**
- ClockRenderer.h
- ClockRenderer.cpp
- ClockTemplate.h

**Geometry folder:**
- CircleTouch.h
- CornerShape.h
- CornerShape.cpp

**Settings folder:**
- AppSettings.h
- SettingsManager.h
- SettingsManager.cpp

**Core folder:**
- CornerType.h

**Drag files into appropriate folders in Solution Explorer**

---

## Step 4: Configure Project Properties

Right-click **OroCpp** project → **Properties**

⚠️ **IMPORTANT**: At top, set:
- **Configuration**: All Configurations
- **Platform**: All Platforms

### General
- **C++ Language Standard**: `ISO C++20 Standard (/std:c++20)`
- **Character Set**: `Use Unicode Character Set`

### C/C++ → General
- **Additional Include Directories**: Add:
  ```
  $(ProjectDir)..\ThirdParty
  ```

### C/C++ → Preprocessor
- **Preprocessor Definitions**: Should include:
  ```
  WIN32_LEAN_AND_MEAN
  NOMINMAX
  UNICODE
  _UNICODE
  ```

### C/C++ → Precompiled Headers
- **Precompiled Header**: `Not Using Precompiled Headers`

### Linker → System
- **SubSystem**: `Windows (/SUBSYSTEM:WINDOWS)`

### Linker → Input
- **Additional Dependencies**: Add (on separate lines or semicolon-separated):
  ```
  gdiplus.lib
  comctl32.lib
  shlwapi.lib
  ```

### Linker → Manifest File
- **Embed Manifest**: `Yes`
- **Additional Manifest Files**: Add:
  ```
  $(ProjectDir)Main\OroCpp.manifest
  ```

### Linker → Advanced
- **Entry Point**: `wWinMainCRTStartup`

Click **OK** to save properties.

---

## Step 5: Build

1. Select configuration: **Debug** or **Release**
2. Select platform: **x64** (recommended) or **Win32**
3. **Build → Build Solution** (or press `Ctrl+Shift+B`)

### Expected Result
```
Build succeeded.
    0 Warning(s)
    0 Error(s)
```

### If Build Fails

**Error: Cannot open include file 'nlohmann/json.hpp'**
→ Download json.hpp (see Step 1)

**Error: unresolved external symbol**
→ Make sure all .cpp files are added to project

**Error: SUBSYSTEM:CONSOLE incompatible**
→ Change Linker → System → SubSystem to Windows

**Error: cannot open file 'gdiplus.lib'**
→ Check Linker → Input → Additional Dependencies

---

## Step 6: Run

1. Press **F5** to run with debugging (or **Ctrl+F5** without debugging)
2. The application should launch!

### What You Should See

✅ **Transparent circular window**
✅ **White clock face** with black border
✅ **Analog clock** showing current time (hour, minute, second hands)
✅ **Updating every second**
✅ **Corner buttons** (top-left: settings, top-right: close)
✅ **Resize grip** (bottom-right corner)

### Test Interactions

**Drag**: Click and drag the clock to move it
**Hover**: Move mouse over corner buttons (they brighten)
**Close**: Click the X button (top-right) to exit
**Settings**: Click the gear button (top-left) - shows "not implemented"
**Persistence**: Close and reopen - window position should be saved

---

## Troubleshooting

### Application Doesn't Start
- Check **Output** window for errors
- Check **Application** event log in Windows

### Window Appears But Is Black
- GDI+ not initialized properly
- Check WinMain.cpp → GdiplusStartup

### Clock Doesn't Update
- Timer not created
- Check MainWindow::OnCreate → SetTimer

### Buttons Don't Work
- Hit testing issue
- Check mouse event handlers in MainWindow

### Settings Not Saved
- Check appsettings.json creation
- Look in executable directory (Debug or Release folder)

### High CPU Usage
- Should be < 1% idle
- Clock updates only once per second
- If high, check for render loop issues

---

## Project Files Location

After building, look in:
- **Debug build**: `cpp-port/x64/Debug/OroCpp.exe`
- **Release build**: `cpp-port/x64/Release/OroCpp.exe`

Settings file created at:
- `cpp-port/x64/Debug/appsettings.json` (or Release)

---

## Quick Reference: Keyboard Shortcuts

| Action | Shortcut |
|--------|----------|
| Build Solution | Ctrl+Shift+B |
| Start Debugging | F5 |
| Start Without Debugging | Ctrl+F5 |
| Stop Debugging | Shift+F5 |
| Clean Solution | Ctrl+Shift+C |

---

## Success Checklist

Before running, verify:
- ✅ json.hpp downloaded and in ThirdParty/nlohmann/
- ✅ All source files added to project
- ✅ Project properties configured (see Step 4)
- ✅ Build completes with 0 errors
- ✅ Target platform is x64 or Win32

After running, verify:
- ✅ Window appears (transparent circular)
- ✅ Clock displays with current time
- ✅ Clock updates every second
- ✅ Window can be dragged
- ✅ Corner buttons respond to hover
- ✅ Close button works
- ✅ appsettings.json created with window position

---

## What's Working Now (After Tasks 1-11)

### Core Features ✅
- Transparent layered window
- Analog clock with real-time updates
- Draggable window
- Corner buttons with proper geometry
- Resize grip (visual only, not functional yet)
- Settings persistence (JSON)
- Keep on top functionality

### Visual Quality ✅
- Anti-aliased rendering
- Smooth transparency
- Proper quarter-circle corner shapes
- Rounded inner corners on buttons
- Hover effects with opacity changes

### Technical ✅
- Modern C++ (C++20, smart pointers)
- GDI+ graphics
- Layered window API
- Path-based hit testing
- Settings debouncing

---

## What's NOT Yet Implemented

- ⏳ Window resize functionality (grip visible but not functional)
- ⏳ Settings dialog
- ⏳ Template selection
- ⏳ Multiple clock templates
- ⏳ Clock face with numbers and tick marks

These will be implemented in future tasks!

---

## Need More Help?

📖 **Detailed Setup**: See `VISUAL_STUDIO_SETUP.md`
📊 **Project Status**: See `PROJECT_STATUS.md`
✅ **Task Details**: See `TASK_*_COMPLETED.md` files

---

**You're ready to build and run!** 🚀

If you've followed all steps, press **F5** and enjoy your native C++ clock application!
