# 🍅 Pomodoro Timer

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Qt 6](https://img.shields.io/badge/Qt-6-green.svg)](https://www.qt.io/)
[![Language: C++17](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B)
[![Platform: Linux](https://img.shields.io/badge/Platform-Linux-orange.svg)](https://www.linux.org/)
[![Status: Production Ready](https://img.shields.io/badge/Status-Production%20Ready-brightgreen.svg)](https://github.com/jarohull-ai/pomo/releases)

---

## 🎯 What is this?

**Pomodoro Timer** is a focus management app built on the Pomodoro Technique. Work for 25 minutes, take a 5-minute break, repeat until your brain stops working. 🧠

Built with **Qt 6** and a passion for productivity.

> **Fun fact:** Tomatoes don't make decisions, but their technique helps YOU make better ones.

---

## ✨ Features

- ⏱️ **Smart Timer** - 25 min work, 5 min break (fully customizable)
- 🔔 **System Notifications** - Never miss the end of a session (D-Bus notifications)
- 📊 **Statistics** - Daily & weekly counters, persistent SQLite history
- 🎨 **Glass Dashboard UI** - Beautiful, modern interface inspired by ASTRA
- 🌙 **Dark/Light Themes** - Eye-safe design for 3 AM coding sessions
- 🌍 **Multilingual** - English, Polish, and extensible to more languages
- ⚙️ **Customizable** - Adjust work/break times to YOUR workflow
- 💾 **Persistent** - Sessions saved to SQLite, settings in QSettings

---

## 📦 Installation

### Arch Linux (Recommended)

```bash
git clone https://github.com/jarohull-ai/pomo.git
cd pomo
./bin/install  # makepkg + pacman -U
```

### Build from Source

**Requirements:**
- Qt 6.12+ (`qt6-base`, `qt6-declarative`, `qt6-quickcontrols2`)
- C++17 compiler (gcc/clang)
- qmake6, make

**Build:**
```bash
git clone https://github.com/jarohull-ai/pomo.git
cd pomo
./bin/build
./build/pomo
```

---

## 🚀 Usage

```bash
# Run application
./build/pomo

# Set language (optional)
POMO_LANG=en ./build/pomo  # English
POMO_LANG=pl ./build/pomo  # Polish
```

### Keyboard Shortcuts

| Key | Action |
|-----|--------|
| `Space` | Start/Stop timer |
| `R` | Reset timer |
| `Q` | Quit application |

### Mouse Controls

- **Start button** - Begin a focus session
- **Pause button** - Pause/Resume
- **Reset button** - Reset timer
- **Settings button** - Open configuration

---

## 📸 Screenshots

### Ready State
![Ready](https://raw.githubusercontent.com/jarohull-ai/pomo/master/screenshots/mockup-ready.svg)

### Working Session
![Working](https://raw.githubusercontent.com/jarohull-ai/pomo/master/screenshots/mockup-working.svg)

### Break Time
![Break](https://raw.githubusercontent.com/jarohull-ai/pomo/master/screenshots/mockup-break.svg)

### Settings
![Settings](https://raw.githubusercontent.com/jarohull-ai/pomo/master/screenshots/mockup-settings.svg)

---

## 🏗️ Architecture

```
pomo/
├── src/
│   ├── pomodoromodel.h/cpp      ← Main logic (Qt signals/slots)
│   ├── dashboardmodel.h/cpp     ← Base data model class
│   ├── main.cpp                 ← Qt Quick entry point
│   ├── theme.h/cpp              ← Color system
│   ├── translator.h/cpp         ← i18n (EN/PL)
│   ├── qml/
│   │   ├── Main.qml             ← Glass dashboard shell
│   │   ├── TelemetryTile.qml    ← Metric tiles
│   │   └── StateStrip.qml       ← Status bar
│   ├── i18n/
│   │   ├── pomo_en.json         ← English strings
│   │   └── pomo_pl.json         ← Polish strings
│   └── resources.qrc            ← Qt resource file
├── bin/
│   ├── build                    ← Build script
│   ├── install                  ← Arch install
│   └── test                     ← Test runner
├── pkgbuild/PKGBUILD           ← Arch packaging
└── pomo.pro                     ← Qt project file
```

### Data Flow

```
Timer ticks (1s)
  ↓
PomodoroModel::onTimerTick()
  ↓
publish("timer", ...) → DashboardModel
  ↓
emit changed() signal
  ↓
QML Main.qml (re-render)
  ↓
UI updates (mm:ss, progress, counters)
```

---

## 🗄️ Database

**Location:** `~/.local/share/jarohull/pomo/pomidora.db`

### Tables

```sql
CREATE TABLE sessions (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  start_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  duration INTEGER,       -- in seconds
  category TEXT           -- "work" or "break"
);

CREATE TABLE settings (
  key TEXT PRIMARY KEY,
  value TEXT
);
```

---

## 🎨 UI/UX

Glass morphism design with:
- Transparent tiles on dark background
- Soft gradient lighting effects
- Responsive layout (adapts to window size)
- Smooth progress animations

**Inspired by:** [ASTRA Dashboard Template](https://github.com/jarohull-ai/ASTRA-UI-Template)

---

## 🧪 Testing

```bash
# Build and run tests
./bin/test

# Or manually
cd build
qmake6 ../tests/pomo_tests.pro
make
QT_QPA_PLATFORM=offscreen ./pomo_tests
```

---

## 📚 Documentation

See [Wiki](https://github.com/jarohull-ai/pomo/wiki) for:
- [Installation Guide](wiki/Installation.md)
- [Architecture Deep Dive](wiki/Architecture.md)
- [Troubleshooting](wiki/Troubleshooting.md)
- [Contributing Guide](CONTRIBUTING.md)

---

## 📸 Screenshots

Coming soon! For now, see the [Wiki](https://github.com/jarohull-ai/pomo/wiki#screenshots) for mockups.

---

## 🐛 Known Issues

| Issue | Solution |
|-------|----------|
| Notifications not working | Install `libnotify`, ensure D-Bus is running |
| App won't start | Check Qt6 is installed: `pacman -Qe \| grep qt6` |
| Timer doesn't tick | Verify system clock is synchronized (NTP) |

---

## 🤝 Contributing

Found a bug or have an idea? Awesome! 🎉

1. Fork the repo
2. Create a feature branch (`git checkout -b feature/amazing-thing`)
3. Commit changes (`git commit -m "Add amazing thing"`)
4. Push (`git push origin feature/amazing-thing`)
5. Open a Pull Request

See [CONTRIBUTING.md](CONTRIBUTING.md) for detailed guidelines.

---

## 📝 License

MIT License - see [LICENSE](LICENSE)

---

## 👨‍💻 Author

**Jaro Hullowicki** ([@jarohull-ai](https://github.com/jarohull-ai))

> I work in 25-minute sprints. This app is my autobiography. 🍅

---

## 🌟 Acknowledgments

- [ASTRA UI Template](https://github.com/jarohull-ai/ASTRA-UI-Template) - glass design inspiration
- [The Pomodoro Technique](https://en.wikipedia.org/wiki/Pomodoro_Technique) - Francesco Cirillo
- All the tomatoes in the world 🍅

---

## 📮 Support

- 🐛 **Bugs:** [GitHub Issues](https://github.com/jarohull-ai/pomo/issues)
- 💡 **Ideas:** [GitHub Discussions](https://github.com/jarohull-ai/pomo/discussions)
- 📧 **Email:** jarohull@gmail.com

---

**Happy focusing! 🍅⏱️✨**
