# Installation Guide

## 📦 System Requirements

- **OS:** Linux (Arch, Ubuntu, Fedora, etc.)
- **Qt 6.12+**
- **C++17 compiler** (gcc 11+, clang 10+)
- **Dependencies:** qmake6, make, libnotify

---

## 🐧 Arch Linux (Recommended)

### From AUR (when available)

```bash
yay -S pomo
# or
paru -S pomo
```

### Build & Install

```bash
git clone https://github.com/jarohull-ai/pomo.git
cd pomo
./bin/install  # This runs: qmake6 + make + makepkg + pacman -U
```

---

## 🔨 Build from Source

### Install Dependencies

**Arch:**
```bash
sudo pacman -S qt6-base qt6-declarative qt6-quickcontrols2 libnotify gcc
```

**Ubuntu/Debian:**
```bash
sudo apt install qt6-qml-module-qtquick qt6-qml-module-qtquick-controls libqt6sql6 libnotify-bin build-essential
```

**Fedora:**
```bash
sudo dnf install qt6-qtbase qt6-qtdeclarative qt6-qtquickcontrols2 libnotify gcc-c++
```

### Build Steps

```bash
# Clone repository
git clone https://github.com/jarohull-ai/pomo.git
cd pomo

# Build
./bin/build

# Run
./build/pomo
```

---

## 🚀 First Run

```bash
# Run with default language (auto-detected)
./build/pomo

# Or specify language
POMO_LANG=en ./build/pomo    # English
POMO_LANG=pl ./build/pomo    # Polish
```

**On first run:**
1. Database is created at `~/.local/share/jarohull/pomo/pomidora.db`
2. Settings are saved to `~/.config/jarohull/pomo.conf`
3. All future sessions are logged

---

## 📍 Data Locations

| File | Location |
|------|----------|
| **Database** | `~/.local/share/jarohull/pomo/pomidora.db` |
| **Settings** | `~/.config/jarohull/pomo.conf` |
| **Logs** | Console output (journalctl if systemd) |

---

## 🐛 Troubleshooting

### "Command not found: qmake6"

```bash
# Check if Qt6 is installed
qmake6 --version

# If not, install it:
# Arch: sudo pacman -S qt6-base
# Ubuntu: sudo apt install qt6-qml-module-qtquick
# Fedora: sudo dnf install qt6-qtbase
```

### "Can't find libQt6Quick.so"

```bash
# Check Qt libraries
ldconfig -p | grep Qt6

# If missing, reinstall Qt:
sudo pacman -Syu qt6-base qt6-declarative
```

### Notifications don't work

```bash
# Check libnotify is installed
notify-send "Test"  # Should show notification

# If fails, install:
sudo pacman -S libnotify
```

### "No such file or directory: build/pomo"

```bash
# Build script might have failed
./bin/build

# Or manually:
mkdir -p build
cd build
qmake6 ..
make -j$(nproc)
./pomo
```

---

## ✅ Verify Installation

```bash
# Check Qt version
qmake6 --version

# Check C++ compiler
g++ --version
# or
clang++ --version

# Test build
cd /path/to/pomo
./bin/build

# Run
./build/pomo
```

---

## 🔄 Update

```bash
cd /path/to/pomo
git pull origin master
./bin/build
./build/pomo
```

---

## 🗑️ Uninstall

**If installed from AUR:**
```bash
sudo pacman -R pomo
```

**If built from source:**
```bash
# Just delete the directory
rm -rf ~/path/to/pomo

# And optionally remove data
rm -rf ~/.local/share/jarohull/pomo
rm ~/.config/jarohull/pomo.conf
```

---

Need help? Open an [Issue](https://github.com/jarohull-ai/pomo/issues)!
