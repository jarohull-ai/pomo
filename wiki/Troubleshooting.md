# Troubleshooting Guide

## 🔍 Common Issues & Solutions

### 1️⃣ Build Fails: "qmake6: command not found"

**Problem:** Qt6 is not installed or not in PATH.

**Solution:**
```bash
# Check if installed
which qmake6
qmake6 --version

# Arch: install Qt6
sudo pacman -S qt6-base qt6-declarative

# Ubuntu/Debian
sudo apt install qt6-qml-module-qtquick

# Fedora
sudo dnf install qt6-qtbase
```

---

### 2️⃣ Build Fails: "undefined reference to `main'"

**Problem:** main.cpp not being compiled.

**Solution:**
```bash
# Make sure main.cpp exists
ls src/main.cpp

# Rebuild
rm -rf build/
./bin/build
```

---

### 3️⃣ Timer Doesn't Start

**Problem:** Clicking Start doesn't begin timer.

**Check:**
1. No error messages in console
2. Try keyboard shortcut: `Space`
3. Check system logs: `journalctl -xe`

**Solution:**
```bash
# Rebuild with debug symbols
cd build
qmake6 -config debug ..
make
./pomo 2>&1 | head -50
```

---

### 4️⃣ Notifications Don't Work

**Problem:** No system notifications when timer ends.

**Prerequisites:**
- libnotify installed
- D-Bus running
- Notification daemon active

**Check:**
```bash
# Test notification
notify-send "Test" "This is a test"

# Check if libnotify is installed
ldconfig -p | grep libnotify

# Check D-Bus
systemctl status dbus

# Check notification daemon
ps aux | grep -i notification
```

**Solution:**
```bash
# Install libnotify
sudo pacman -S libnotify

# Start D-Bus
sudo systemctl start dbus

# Install notification daemon if needed
sudo pacman -S dunst  # or notify-osd, etc.
```

---

### 5️⃣ Application Crashes on Start

**Problem:** Segmentation fault or immediate crash.

**Debug:**
```bash
# Run with verbose output
./build/pomo 2>&1

# Or with GDB
gdb ./build/pomo
(gdb) run
(gdb) backtrace

# Check library dependencies
ldd ./build/pomo | grep "not found"
```

**Common causes:**
- Missing Qt libraries
- Incompatible Qt version
- Missing dependencies

**Solution:**
```bash
# Reinstall Qt
sudo pacman -S qt6-base qt6-declarative qt6-quickcontrols2

# Check library versions
qmake6 --version
g++ --version
```

---

### 6️⃣ Database Locked / "Cannot Open Database"

**Problem:** "database is locked" error.

**Cause:** App running multiple times or database corruption.

**Solution:**
```bash
# Close all pomo instances
killall pomo

# Check database
sqlite3 ~/.local/share/jarohull/pomo/pomidora.db ".tables"

# If corrupted, backup and recreate
mv ~/.local/share/jarohull/pomo/pomidora.db \
   ~/.local/share/jarohull/pomo/pomidora.db.bak

# Restart app - new DB will be created
./build/pomo
```

---

### 7️⃣ Settings Not Persisting

**Problem:** Timer times reset after restart.

**Check:**
```bash
# Settings location
cat ~/.config/jarohull/pomo.conf

# Check if writable
ls -la ~/.config/jarohull/
```

**Solution:**
```bash
# Fix permissions
chmod 755 ~/.config/jarohull/
chmod 644 ~/.config/jarohull/pomo.conf

# Or delete and let app recreate
rm -f ~/.config/jarohull/pomo.conf
./build/pomo  # Will recreate with defaults
```

---

### 8️⃣ Timer Ticks Wrong (Too Fast/Slow)

**Problem:** Timer doesn't tick at correct speed.

**Cause:** System clock drift or QTimer not accurate.

**Check:**
```bash
# Verify system clock
date
timedatectl  # on systemd

# Check NTP sync
timedatectl show
# or
ntpstat
```

**Solution:**
```bash
# Sync time
sudo ntpdate -s time.nist.gov
# or on systemd
sudo systemctl restart systemd-timesyncd
```

---

### 9️⃣ UI Not Rendering / Blank Window

**Problem:** App starts but window is blank or frozen.

**Check:**
```bash
# Check QML errors
./build/pomo 2>&1 | grep -i "qml\|error\|fail"

# Check if OpenGL is available
glxinfo | grep "OpenGL version"
```

**Solution:**
```bash
# Disable hardware acceleration
QT_XCB_GL_INTEGRATION=none ./build/pomo

# Or force software rendering
QT_QPA_PLATFORM=offscreen ./build/pomo

# Install graphics drivers
sudo pacman -S xf86-video-amd  # or intel, nvidia, etc.
```

---

### 🔟 App Works but Language is Wrong

**Problem:** App not in English/Polish.

**Check:**
```bash
# Current language setting
env | grep POMO_LANG

# System language
locale
```

**Solution:**
```bash
# Force English
POMO_LANG=en ./build/pomo

# Force Polish
POMO_LANG=pl ./build/pomo

# Check translation files
ls src/i18n/pomo_*.json
```

---

## 📋 Diagnostic Checklist

Before reporting an issue, please run:

```bash
#!/bin/bash

echo "=== System ==="
uname -a
cat /etc/os-release | grep PRETTY_NAME

echo "=== Qt ==="
qmake6 --version

echo "=== C++ Compiler ==="
g++ --version

echo "=== Pomo ==="
./build/pomo --version 2>/dev/null || echo "No version flag"

echo "=== Dependencies ==="
ldd ./build/pomo | grep "not found"

echo "=== Database ==="
sqlite3 ~/.local/share/jarohull/pomo/pomidora.db ".tables" 2>/dev/null || echo "DB missing"

echo "=== Settings ==="
cat ~/.config/jarohull/pomo.conf 2>/dev/null || echo "Settings missing"

echo "=== Running test ==="
./bin/test 2>&1 | tail -5
```

Include this output when [reporting an issue](https://github.com/jarohull-ai/pomo/issues).

---

## 🆘 Still Stuck?

1. **Check [Issues](https://github.com/jarohull-ai/pomo/issues)** - someone might have had the same problem
2. **Search GitHub** - use keywords from your error
3. **Ask on [Discussions](https://github.com/jarohull-ai/pomo/discussions)**
4. **Email:** jarohull@gmail.com

---

**Happy troubleshooting! 🍅🔧**
