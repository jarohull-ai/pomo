# 🍅 Pomodoro Timer

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Qt 6](https://img.shields.io/badge/Qt-6-green.svg)](https://www.qt.io/)
[![Language: C++](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B)
[![Platform: Linux](https://img.shields.io/badge/Platform-Linux-orange.svg)](https://www.linux.org/)
[![Status: Ready](https://img.shields.io/badge/Status-Production%20Ready-brightgreen.svg)](#)

---

## 🎯 Co to jest?

**Pomodoro Timer** to aplikacja do zarządzania czasem oparta na metodzie Pomodoro. Pracujesz 25 minut, robisz sobie przerwę 5 minut, i powtarzasz aż twój mózg nie będzie już w stanie funkcjonować. 🧠

Tworzona z **Qt 6** i **passion** do produktywności.

> **Fakt:** Pomidory nie podejmują decyzji, ale ich metoda pomaga CI je podejmować.

---

## ✨ Funkcjonalności

- ⏱️ **Inteligentny timer** - 25 min pracy, 5 min przerwy (edytowalne)
- 🔔 **Powiadomienia systemowe** - nigdy nie przegapisz końca sesji (D-Bus notifications)
- 📊 **Statystyki** - licznik dzisiaj + tygodniowo, historia w SQLite
- 🎨 **Glass dashboard UI** - piękny, nowoczesny interfejs (inspirowany ASTRA)
- 🌙 **Temat ciemny/jasny** - bezpieczeństwo dla oczu o 3 nad ranem
- 🌍 **Multilingual** - Polskiego czy Angielskiego? Mamy oba!
- ⚙️ **Konfiguracja** - dostosuj czasy pracy/przerwy do swoich potrzeb
- 💾 **Trwałość** - sesje zapisane w SQLite, ustawienia w QSettings

---

## 📦 Instalacja

### Arch Linux (Rekomendowany)

```bash
# Zainstalować pomo z AUR (kiedy będzie)
git clone https://github.com/jarohull-ai/pomo.git
cd pomo
./bin/install  # makepkg + pacman -U
```

### Build ze źródła

**Wymagania:**
- Qt 6.12+ (`qt6-base`, `qt6-declarative`, `qt6-quickcontrols2`)
- C++17 compiler (gcc, clang)
- qmake6
- make

**Build:**
```bash
git clone https://github.com/jarohull-ai/pomo.git
cd pomo
./bin/build
./build/pomo
```

---

## 🚀 Użytkowanie

```bash
# Uruchomić aplikację
./build/pomo

# Zmienna ENV dla języka (opcjonalnie)
POMO_LANG=pl ./build/pomo  # Polski
POMO_LANG=en ./build/pomo  # English
```

### Klawisze skrótów

| Klawisz | Akcja |
|---------|-------|
| `Space` | Start/Stop timer |
| `R` | Reset timer |
| `Q` | Wyjście z aplikacji |

### Kontrola myszą

- **Start button** - rozpocznij sesję
- **Pause button** - wznów/pauza
- **Reset button** - resetuj timer
- **Settings button** - otwórz ustawienia

---

## 🏗️ Architektura

```
pomo/
├── src/
│   ├── pomodoromodel.h/cpp      ← Główna logika (Qt signals/slots)
│   ├── dashboardmodel.h/cpp     ← Bazowa klasa dla modelu danych
│   ├── main.cpp                 ← Qt Quick entry point
│   ├── theme.h/cpp              ← System kolorów
│   ├── translator.h/cpp         ← i18n (EN/PL)
│   ├── qml/
│   │   ├── Main.qml             ← Glass dashboard shell
│   │   ├── TelemetryTile.qml    ← Metryk tiles
│   │   └── StateStrip.qml       ← Dolny panel stanu
│   ├── i18n/
│   │   ├── pomo_en.json
│   │   └── pomo_pl.json
│   └── resources.qrc            ← Qt resource file
├── bin/
│   ├── build                    ← Skrypt budowania
│   ├── install                  ← Instalacja (Arch)
│   └── test                     ← Uruchamianie testów
├── pkgbuild/
│   └── PKGBUILD                 ← Arch Linux packaging
└── pomo.pro                     ← Qt project file
```

### Przepływ danych

```
Timer ticks (1s)
  ↓
PomodoroModel::onTimerTick()
  ↓
publish("timer", ...) → DashboardModel
  ↓
emit changed() signal
  ↓
QML Main.qml (re-render tiles)
  ↓
UI aktualizuje (mm:ss, progress bar, licznik)
```

---

## 🗄️ Baza danych

**Lokalizacja:** `~/.local/share/jarohull/pomo/pomidora.db`

### Tabele

```sql
-- Sesje pracy
CREATE TABLE sessions (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  start_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  duration INTEGER,       -- w sekundach
  category TEXT           -- "work" / "break"
);

-- Ustawienia użytkownika
CREATE TABLE settings (
  key TEXT PRIMARY KEY,
  value TEXT
);
```

---

## 🎨 UI/UX

Aplikacja używa **glass morphism** design z:
- Przezroczystymi kafelkami (tiles) na ciemnym tle
- Miękkim lightingiem (gradients)
- Responsywnym layoutem (dostosowuje się do rozmiaru okna)
- Animacjami postępu

**Inspiracja:** [ASTRA](https://github.com/jarohull-ai/ASTRA) dashboard template

---

## 🧪 Testowanie

```bash
# Build + test
./bin/test

# Lub ręcznie
cd build
qmake6 ../tests/pomo_tests.pro
make
QT_QPA_PLATFORM=offscreen ./pomo_tests
```

---

## 📚 Wiki

Więcej szczegółów w [Wiki](https://github.com/jarohull-ai/pomo/wiki):
- [Instrukcja instalacji](wiki/Installation.md)
- [Architektura](wiki/Architecture.md)
- [Troubleshooting](wiki/Troubleshooting.md)
- [Contributing](CONTRIBUTING.md)

---

## 🐛 Znane problemy

| Problem | Rozwiązanie |
|---------|------------|
| Powiadomienia nie działają | Zainstaluj `libnotify` i upewnij się że D-Bus jest uruchomiony |
| Aplikacja nie startuje | Sprawdź czy Qt6 libraries są zainstalowane: `pacman -Qe \| grep qt6` |
| Timer nie tyka | Upewnij się że system clock jest synchronizowany (NTP) |

---

## 🤝 Contributing

Chcesz pomóc? Super! 🎉

1. Fork repo
2. Stwórz branch (`git checkout -b feature/amazing-thing`)
3. Commit zmiany (`git commit -m "Add amazing thing"`)
4. Push (`git push origin feature/amazing-thing`)
5. Otwórz Pull Request

**Konwencje:**
- C++ code style: Qt/LLVM (use clang-format)
- Commit messages: imperatywne, konkretne
- QML: camelCase dla properties, PascalCase dla components

---

## 📝 Licencja

MIT License - zobacz [LICENSE](LICENSE)

---

## 👨‍💻 Autor

**Jaro Hullowicki** ([@jarohull-ai](https://github.com/jarohull-ai))

> Pracuję w 25-minutowych sprintach. To aplikacja. To autobiografia. 🍅

---

## 🌟 Acknowledgments

- [ASTRA UI Template](https://github.com/jarohull-ai/ASTRA-UI-Template) - glass design
- [The Pomodoro Technique](https://en.wikipedia.org/wiki/Pomodoro_Technique) - Francesco Cirillo
- Wszystkie pomidory świata 🍅

---

## 📮 Feedback & Support

- 🐛 **Bug reports:** [GitHub Issues](https://github.com/jarohull-ai/pomo/issues)
- 💡 **Feature requests:** [GitHub Discussions](https://github.com/jarohull-ai/pomo/discussions)
- 📧 **Email:** jarohull@gmail.com

---

**Happy focusing! 🍅⏱️✨**
